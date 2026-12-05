#ifndef UDPRECEIVER_H
#define UDPRECEIVER_H

#include <QObject>
#include <QUdpSocket>
#include <QHostAddress>

/**
 * @brief Non-blocking UDP datagram receiver.
 */
class UdpReceiver : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool listening READ isListening NOTIFY listeningChanged)
    Q_PROPERTY(quint16 port READ port NOTIFY listeningChanged)

public:
    explicit UdpReceiver(QObject *parent = nullptr);

    bool isListening() const;
    quint16 port() const;

    bool startListening(quint16 port, const QHostAddress &bindAddr = QHostAddress::AnyIPv4);
    void stopListening();

signals:
    void listeningChanged();
    void datagramReceived(const QByteArray &data, const QString &senderIp, quint16 senderPort);
    void errorOccurredMsg(const QString &message);

private slots:
    void onReadyRead();

private:
    QUdpSocket *m_socket;
    bool m_listening;
    quint16 m_port;
};

#endif // UDPRECEIVER_H
