#include "UdpSender.h"

#include <QHostAddress>

UdpSender::UdpSender(QObject *parent)
    : QObject(parent)
    , m_socket(new QUdpSocket(this))
{
}

qint64 UdpSender::sendDatagram(const QByteArray &data, const QString &host, quint16 port)
{
    const QHostAddress addr(host);
    const qint64 written = m_socket->writeDatagram(data, addr.isNull() ? QHostAddress::LocalHost : addr, port);
    if (written < 0) {
        emit sendFailed(m_socket->errorString());
    } else {
        emit datagramSent(written);
    }
    return written;
}
