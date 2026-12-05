#include "NetworkManager.h"
#include "UdpReceiver.h"
#include "UdpSender.h"

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent)
    , m_udpReceiver(new UdpReceiver(this))
    , m_udpSender(new UdpSender(this))
    , m_tcpServer(new QTcpServer(this))
    , m_tcpClient(new QTcpSocket(this))
    , m_udpPort(5010)
    , m_tcpPort(5015)
    , m_packetCount(0)
    , m_droppedPacketCount(0)
    , m_latencyMs(1.8)
    , m_liveSourceActive(false)
{
    connect(m_udpReceiver, &UdpReceiver::listeningChanged, this, &NetworkManager::transportChanged);
    connect(m_udpReceiver, &UdpReceiver::datagramReceived, this,
            [this](const QByteArray &data, const QString &ip, quint16 port) {
        m_liveSourceActive = true;
        emit rawPacketReceived(data, QStringLiteral("UDP %1:%2").arg(ip).arg(port));
    });
    connect(m_udpReceiver, &UdpReceiver::errorOccurredMsg, this, [this](const QString &err) {
        emit logMessage(QStringLiteral("[UDP RX ERROR] %1").arg(err));
    });

    connect(m_tcpServer, &QTcpServer::newConnection, this, &NetworkManager::onTcpNewConnection);
    connect(m_tcpClient, &QTcpSocket::readyRead, this, &NetworkManager::onTcpClientReadyRead);
    connect(m_tcpClient, &QTcpSocket::stateChanged, this, &NetworkManager::onTcpClientStateChanged);
}

bool NetworkManager::udpListening() const { return m_udpReceiver->isListening(); }
bool NetworkManager::tcpServerListening() const { return m_tcpServer->isListening(); }
bool NetworkManager::tcpClientConnected() const { return m_tcpClient->state() == QAbstractSocket::ConnectedState; }
quint16 NetworkManager::udpPort() const { return m_udpPort; }
quint16 NetworkManager::tcpPort() const { return m_tcpPort; }

int NetworkManager::packetCount() const { return m_packetCount; }
int NetworkManager::droppedPacketCount() const { return m_droppedPacketCount; }
double NetworkManager::latencyMs() const { return m_latencyMs; }
bool NetworkManager::liveSourceActive() const { return m_liveSourceActive; }

bool NetworkManager::startUdp(quint16 port)
{
    m_udpPort = port;
    const bool ok = m_udpReceiver->startListening(port);
    if (ok)
        emit logMessage(QStringLiteral("[UDP] Listening on port %1").arg(port));
    emit transportChanged();
    return ok;
}

void NetworkManager::stopUdp()
{
    m_udpReceiver->stopListening();
    emit logMessage(QStringLiteral("[UDP] Stopped"));
    emit transportChanged();
}

bool NetworkManager::startTcpServer(quint16 port)
{
    stopTcpServer();
    m_tcpPort = port;
    if (!m_tcpServer->listen(QHostAddress::AnyIPv4, port)) {
        emit logMessage(QStringLiteral("[TCP SERVER ERROR] %1").arg(m_tcpServer->errorString()));
        return false;
    }
    emit logMessage(QStringLiteral("[TCP SERVER] Listening on port %1").arg(port));
    emit transportChanged();
    return true;
}

void NetworkManager::stopTcpServer()
{
    for (QTcpSocket *client : m_tcpServerClients) {
        client->disconnectFromHost();
        client->deleteLater();
    }
    m_tcpServerClients.clear();
    if (m_tcpServer->isListening()) {
        m_tcpServer->close();
        emit logMessage(QStringLiteral("[TCP SERVER] Stopped"));
    }
    emit transportChanged();
}

bool NetworkManager::connectTcpClient(const QString &host, quint16 port)
{
    m_tcpClient->abort();
    m_tcpClient->connectToHost(host, port);
    emit logMessage(QStringLiteral("[TCP CLIENT] Connecting to %1:%2").arg(host).arg(port));
    return true;
}

void NetworkManager::disconnectTcpClient()
{
    m_tcpClient->disconnectFromHost();
    emit transportChanged();
}

void NetworkManager::sendUdp(const QByteArray &payload, const QString &host, quint16 port)
{
    m_udpSender->sendDatagram(payload, host, port);
}

void NetworkManager::sendTcp(const QByteArray &payload)
{
    if (m_tcpClient->state() == QAbstractSocket::ConnectedState) {
        m_tcpClient->write(payload);
    }
    for (QTcpSocket *client : m_tcpServerClients) {
        if (client->state() == QAbstractSocket::ConnectedState)
            client->write(payload);
    }
}

void NetworkManager::recordPacketProcessed(bool valid)
{
    if (valid)
        ++m_packetCount;
    else
        ++m_droppedPacketCount;
    emit statsChanged();
}

void NetworkManager::setSimulatedLatencyMs(double ms)
{
    if (!qFuzzyCompare(m_latencyMs, ms)) {
        m_latencyMs = ms;
        emit statsChanged();
    }
}

void NetworkManager::onTcpNewConnection()
{
    while (m_tcpServer->hasPendingConnections()) {
        QTcpSocket *client = m_tcpServer->nextPendingConnection();
        m_tcpServerClients.append(client);
        connect(client, &QTcpSocket::readyRead, this, &NetworkManager::onTcpServerClientReadyRead);
        connect(client, &QTcpSocket::disconnected, this, [this, client]() {
            m_tcpServerClients.removeAll(client);
            client->deleteLater();
        });
        emit logMessage(QStringLiteral("[TCP SERVER] Client connected from %1").arg(client->peerAddress().toString()));
    }
}

void NetworkManager::onTcpServerClientReadyRead()
{
    auto *client = qobject_cast<QTcpSocket *>(sender());
    if (!client)
        return;
    const QByteArray data = client->readAll();
    if (!data.isEmpty()) {
        m_liveSourceActive = true;
        emit rawPacketReceived(data, QStringLiteral("TCP-SRV %1").arg(client->peerAddress().toString()));
    }
}

void NetworkManager::onTcpClientReadyRead()
{
    const QByteArray data = m_tcpClient->readAll();
    if (!data.isEmpty()) {
        m_liveSourceActive = true;
        emit rawPacketReceived(data, QStringLiteral("TCP-CLI"));
    }
}

void NetworkManager::onTcpClientStateChanged(QAbstractSocket::SocketState state)
{
    if (state == QAbstractSocket::ConnectedState)
        emit logMessage(QStringLiteral("[TCP CLIENT] Connected"));
    else if (state == QAbstractSocket::UnconnectedState)
        emit logMessage(QStringLiteral("[TCP CLIENT] Disconnected"));
    emit transportChanged();
}
