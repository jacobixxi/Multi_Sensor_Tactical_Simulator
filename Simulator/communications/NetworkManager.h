#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>

class UdpReceiver;
class UdpSender;

/**
 * @brief Coordinates non-blocking UDP and TCP client/server transport layers.
 */
class NetworkManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool udpListening READ udpListening NOTIFY transportChanged)
    Q_PROPERTY(bool tcpServerListening READ tcpServerListening NOTIFY transportChanged)
    Q_PROPERTY(bool tcpClientConnected READ tcpClientConnected NOTIFY transportChanged)
    Q_PROPERTY(quint16 udpPort READ udpPort NOTIFY transportChanged)
    Q_PROPERTY(quint16 tcpPort READ tcpPort NOTIFY transportChanged)
    Q_PROPERTY(int packetCount READ packetCount NOTIFY statsChanged)
    Q_PROPERTY(int droppedPacketCount READ droppedPacketCount NOTIFY statsChanged)
    Q_PROPERTY(double latencyMs READ latencyMs NOTIFY statsChanged)
    Q_PROPERTY(bool liveSourceActive READ liveSourceActive NOTIFY statsChanged)

public:
    explicit NetworkManager(QObject *parent = nullptr);

    bool udpListening() const;
    bool tcpServerListening() const;
    bool tcpClientConnected() const;
    quint16 udpPort() const;
    quint16 tcpPort() const;

    int packetCount() const;
    int droppedPacketCount() const;
    double latencyMs() const;
    bool liveSourceActive() const;

    Q_INVOKABLE bool startUdp(quint16 port);
    Q_INVOKABLE void stopUdp();
    Q_INVOKABLE bool startTcpServer(quint16 port);
    Q_INVOKABLE void stopTcpServer();
    Q_INVOKABLE bool connectTcpClient(const QString &host, quint16 port);
    Q_INVOKABLE void disconnectTcpClient();

    void sendUdp(const QByteArray &payload, const QString &host, quint16 port);
    void sendTcp(const QByteArray &payload);
    void recordPacketProcessed(bool valid);
    void setSimulatedLatencyMs(double ms);

signals:
    void transportChanged();
    void statsChanged();
    void rawPacketReceived(const QByteArray &data, const QString &transportTag);
    void logMessage(const QString &msg);

private slots:
    void onTcpNewConnection();
    void onTcpServerClientReadyRead();
    void onTcpClientReadyRead();
    void onTcpClientStateChanged(QAbstractSocket::SocketState state);

private:
    UdpReceiver *m_udpReceiver;
    UdpSender *m_udpSender;
    QTcpServer *m_tcpServer;
    QList<QTcpSocket *> m_tcpServerClients;
    QTcpSocket *m_tcpClient;

    quint16 m_udpPort;
    quint16 m_tcpPort;
    int m_packetCount;
    int m_droppedPacketCount;
    double m_latencyMs;
    bool m_liveSourceActive;
};

#endif // NETWORKMANAGER_H
