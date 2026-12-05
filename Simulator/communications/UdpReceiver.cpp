#include "UdpReceiver.h"

UdpReceiver::UdpReceiver(QObject *parent)
    : QObject(parent)
    , m_socket(new QUdpSocket(this))
    , m_listening(false)
    , m_port(0)
{
    connect(m_socket, &QUdpSocket::readyRead, this, &UdpReceiver::onReadyRead);
}

bool UdpReceiver::isListening() const { return m_listening; }
quint16 UdpReceiver::port() const { return m_port; }

bool UdpReceiver::startListening(quint16 port, const QHostAddress &bindAddr)
{
    stopListening();
    if (!m_socket->bind(bindAddr, port, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
        emit errorOccurredMsg(m_socket->errorString());
        return false;
    }
    m_listening = true;
    m_port = m_socket->localPort();
    emit listeningChanged();
    return true;
}

void UdpReceiver::stopListening()
{
    if (m_socket->state() != QAbstractSocket::UnconnectedState)
        m_socket->close();
    if (m_listening) {
        m_listening = false;
        m_port = 0;
        emit listeningChanged();
    }
}

void UdpReceiver::onReadyRead()
{
    while (m_socket->hasPendingDatagrams()) {
        QByteArray buf;
        buf.resize(static_cast<int>(m_socket->pendingDatagramSize()));
        QHostAddress sender;
        quint16 senderPort = 0;
        const qint64 readBytes = m_socket->readDatagram(buf.data(), buf.size(), &sender, &senderPort);
        if (readBytes > 0) {
            buf.truncate(static_cast<int>(readBytes));
            emit datagramReceived(buf, sender.toString(), senderPort);
        }
    }
}
