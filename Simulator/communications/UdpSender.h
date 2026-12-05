#ifndef UDPSENDER_H
#define UDPSENDER_H

#include <QObject>
#include <QUdpSocket>

/**
 * @brief Non-blocking UDP datagram transmitter.
 */
class UdpSender : public QObject
{
    Q_OBJECT

public:
    explicit UdpSender(QObject *parent = nullptr);

    qint64 sendDatagram(const QByteArray &data, const QString &host, quint16 port);

signals:
    void datagramSent(qint64 bytes);
    void sendFailed(const QString &reason);

private:
    QUdpSocket *m_socket;
};

#endif // UDPSENDER_H
