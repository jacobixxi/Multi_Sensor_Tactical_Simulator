#ifndef PROTOCOLMANAGER_H
#define PROTOCOLMANAGER_H

#include <QObject>
#include <QStringList>

class NetworkManager;
class TrackModel;
class OwnShipModel;

/**
 * @brief Routes incoming/outgoing packets across ASTERIX CAT-048, NMEA-0183, and Custom Binary adapters.
 */
class ProtocolManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString activeProtocol READ activeProtocol WRITE setActiveProtocol NOTIFY protocolChanged)
    Q_PROPERTY(QStringList protocolLog READ protocolLog NOTIFY logUpdated)
    Q_PROPERTY(QString lastDecodeStatus READ lastDecodeStatus NOTIFY logUpdated)

public:
    explicit ProtocolManager(NetworkManager *network,
                             TrackModel *tracks,
                             OwnShipModel *ownShip,
                             QObject *parent = nullptr);

    QString activeProtocol() const;
    void setActiveProtocol(const QString &protocol);

    QStringList protocolLog() const;
    QString lastDecodeStatus() const;

    Q_INVOKABLE void injectSyntheticPacket(const QString &protocolName);
    Q_INVOKABLE void injectMalformedTestPacket();
    Q_INVOKABLE void clearLog();

public slots:
    void onRawPacketReceived(const QByteArray &packet, const QString &transportTag);

signals:
    void protocolChanged();
    void logUpdated();
    void trackUpdatedFromProtocol();

private:
    void appendLog(const QString &entry);
    bool handleAsterix(const QByteArray &packet, const QString &tag);
    bool handleNmea(const QByteArray &packet, const QString &tag);
    bool handleBinary(const QByteArray &packet, const QString &tag);

    NetworkManager *m_network;
    TrackModel *m_tracks;
    OwnShipModel *m_ownShip;
    QString m_activeProtocol;
    QStringList m_log;
    QString m_lastDecodeStatus;
};

#endif // PROTOCOLMANAGER_H
