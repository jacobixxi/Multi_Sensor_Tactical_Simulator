#include "ProtocolManager.h"
#include "NetworkManager.h"
#include "core/CoordinateEngine.h"
#include "models/OwnShipModel.h"
#include "models/TrackModel.h"
#include "protocols/AsterixParser.h"
#include "protocols/BinaryMessageParser.h"
#include "protocols/NmeaParser.h"

#include <QDateTime>
#include <QUuid>

ProtocolManager::ProtocolManager(NetworkManager *network,
                                 TrackModel *tracks,
                                 OwnShipModel *ownShip,
                                 QObject *parent)
    : QObject(parent)
    , m_network(network)
    , m_tracks(tracks)
    , m_ownShip(ownShip)
    , m_activeProtocol(QStringLiteral("ASTERIX"))
    , m_lastDecodeStatus(QStringLiteral("SIMULATED BUS READY"))
{
    if (m_network) {
        connect(m_network, &NetworkManager::rawPacketReceived,
                this, &ProtocolManager::onRawPacketReceived);
        connect(m_network, &NetworkManager::logMessage,
                this, &ProtocolManager::appendLog);
    }
}

QString ProtocolManager::activeProtocol() const { return m_activeProtocol; }

void ProtocolManager::setActiveProtocol(const QString &protocol)
{
    if (m_activeProtocol == protocol)
        return;
    m_activeProtocol = protocol;
    emit protocolChanged();
}

QStringList ProtocolManager::protocolLog() const { return m_log; }
QString ProtocolManager::lastDecodeStatus() const { return m_lastDecodeStatus; }

void ProtocolManager::clearLog()
{
    m_log.clear();
    m_lastDecodeStatus = QStringLiteral("LOG CLEARED");
    emit logUpdated();
}

void ProtocolManager::appendLog(const QString &entry)
{
    const QString ts = QDateTime::currentDateTimeUtc().toString(QStringLiteral("HH:mm:ss"));
    m_log.prepend(QStringLiteral("[%1] %2").arg(ts, entry));
    while (m_log.size() > 40)
        m_log.removeLast();
    emit logUpdated();
}

void ProtocolManager::injectSyntheticPacket(const QString &protocolName)
{
    if (!m_ownShip)
        return;

    QByteArray pkt;
    if (protocolName == QLatin1String("ASTERIX")) {
        AsterixCat048Record rec;
        rec.sac = 12;
        rec.sic = 4;
        rec.timeOfDaySeconds = 44140.5;
        rec.hasPosition = true;
        rec.rhoNM = 31.25;
        rec.thetaDeg = 124.5;
        rec.hasTrackNumber = true;
        rec.trackNumber = 48;
        rec.hasVelocity = true;
        rec.groundSpeedKnots = 320.0;
        rec.headingDeg = 275.0;
        pkt = AsterixParser::encodeCat048Record(rec);
    } else if (protocolName == QLatin1String("NMEA")) {
        NmeaTtmRecord ttm;
        ttm.targetNumber = 91;
        ttm.rangeNM = 21.8;
        ttm.bearingDeg = 238.4;
        ttm.speedKnots = 17.5;
        ttm.courseDeg = 54.0;
        ttm.cpaNM = 3.2;
        ttm.tcpaMin = 19.0;
        ttm.targetName = QStringLiteral("NMEA-TGT");
        ttm.status = QStringLiteral("T");
        pkt = NmeaParser::encodeTtm(ttm);
    } else {
        CustomBinaryTrackMsg bin;
        bin.trackNumber = 77;
        bin.category = QStringLiteral("SUB");
        bin.allegiance = QStringLiteral("HST");
        bin.bearingDeg = 304.0;
        bin.rangeNM = 16.4;
        bin.courseDeg = 140.0;
        bin.speedKnots = 9.5;
        bin.quality = 86;
        bin.sensorId = QStringLiteral("HULL_SNR");
        pkt = BinaryMessageParser::encodeTrackFrame(bin);
    }

    if (m_network && m_network->udpListening()) {
        m_network->sendUdp(pkt, QStringLiteral("127.0.0.1"), m_network->udpPort());
    } else {
        onRawPacketReceived(pkt, QStringLiteral("SYNTHETIC-LOOPBACK"));
    }
}

void ProtocolManager::injectMalformedTestPacket()
{
    const QByteArray corrupt("\x30\x00\x20\xFF\xDE\xAD", 6);
    onRawPacketReceived(corrupt, QStringLiteral("FAULT-INJECT"));
}

void ProtocolManager::onRawPacketReceived(const QByteArray &packet, const QString &transportTag)
{
    if (packet.isEmpty())
        return;

    bool decoded = false;
    if (packet.startsWith('$') || packet.startsWith('!')) {
        decoded = handleNmea(packet, transportTag);
    } else if (packet.size() >= 2 && static_cast<quint8>(packet.at(0)) == 0xAE && static_cast<quint8>(packet.at(1)) == 0x51) {
        decoded = handleBinary(packet, transportTag);
    } else {
        decoded = handleAsterix(packet, transportTag);
    }

    if (m_network)
        m_network->recordPacketProcessed(decoded);
    if (decoded)
        emit trackUpdatedFromProtocol();
}

bool ProtocolManager::handleAsterix(const QByteArray &packet, const QString &tag)
{
    QVector<AsterixCat048Record> recs;
    QString err;
    if (!AsterixParser::decodeCat048Block(packet, &recs, &err)) {
        m_lastDecodeStatus = QStringLiteral("DROPPED ASTERIX: %1").arg(err);
        appendLog(QStringLiteral("[%1] ASTERIX error: %2").arg(tag, err));
        return false;
    }

    for (const AsterixCat048Record &rec : recs) {
        if (!rec.hasPosition)
            continue;
        TrackItem t;
        t.trackId = QStringLiteral("%1").arg(rec.hasTrackNumber ? rec.trackNumber : 48, 4, 10, QLatin1Char('0'));
        t.uid = QUuid::createUuid().toString(QUuid::WithoutBraces);
        t.category = (rec.groundSpeedKnots > 80.0) ? QStringLiteral("AIR") : QStringLiteral("SRF");
        t.allegiance = QStringLiteral("UNK");
        t.classification = QStringLiteral("ASTERIX CAT-048 Track");
        t.bearing = rec.thetaDeg;
        t.range = rec.rhoNM;
        CoordinateEngine::bearingRangeToLatLon(m_ownShip->latitude(), m_ownShip->longitude(),
                                               t.bearing, t.range, &t.latitude, &t.longitude);
        t.altitudeOrDepth = (t.category == QLatin1String("AIR")) ? 5500.0 : 0.0;
        t.altitudeDepthText = TrackModel::formatAltDepth(t.category, t.altitudeOrDepth);
        t.course = rec.hasVelocity ? rec.headingDeg : 0.0;
        t.speed = rec.hasVelocity ? rec.groundSpeedKnots : 0.0;
        t.quality = 92;
        t.sensorId = QStringLiteral("AIR_RDR");
        t.sensorSource = QStringLiteral("ASTERIX CAT-048");
        t.status = QStringLiteral("TRACKING");
        t.sensorEnabled = true;
        t.behaviorMode = QStringLiteral("AUTO");
        t.activeTactic = QStringLiteral("CRUISE");
        t.baseSpeed = t.speed;
        t.targetCourse = t.course;
        t.targetSpeed = t.speed;
        t.tacticTimer = 0.0;
        t.emconTimer = 0.0;
        t.ageSeconds = 0.0;
        t.trailTimer = 0.0;
        t.detectedTime = QDateTime::currentDateTimeUtc().toString(QStringLiteral("HH:mm:ssZ"));
        t.lastUpdateTime = t.detectedTime;
        m_tracks->upsertExternalTrack(t);
    }

    m_lastDecodeStatus = QStringLiteral("ASTERIX CAT-048 OK (%1 rec)").arg(recs.size());
    appendLog(QStringLiteral("[%1] Decoded ASTERIX CAT-048 (%2 bytes)").arg(tag).arg(packet.size()));
    return true;
}

bool ProtocolManager::handleNmea(const QByteArray &packet, const QString &tag)
{
    const QList<QByteArray> lines = packet.split('\n');
    int okCount = 0;
    QString lastErr;

    for (const QByteArray &line : lines) {
        const QByteArray trimmed = line.trimmed();
        if (trimmed.isEmpty())
            continue;

        if (trimmed.contains("TTM")) {
            NmeaTtmRecord ttm;
            if (NmeaParser::parseTtm(trimmed, &ttm, &lastErr)) {
                TrackItem t;
                t.trackId = QStringLiteral("%1").arg(ttm.targetNumber, 4, 10, QLatin1Char('0'));
                t.uid = QUuid::createUuid().toString(QUuid::WithoutBraces);
                t.category = QStringLiteral("SRF");
                t.allegiance = QStringLiteral("UNK");
                t.classification = ttm.targetName.isEmpty() ? QStringLiteral("NMEA TTM Contact") : ttm.targetName;
                t.bearing = ttm.bearingDeg;
                t.range = ttm.rangeNM;
                CoordinateEngine::bearingRangeToLatLon(m_ownShip->latitude(), m_ownShip->longitude(),
                                                       t.bearing, t.range, &t.latitude, &t.longitude);
                t.altitudeOrDepth = 0.0;
                t.altitudeDepthText = TrackModel::formatAltDepth(t.category, 0.0);
                t.course = ttm.courseDeg;
                t.speed = ttm.speedKnots;
                t.quality = 88;
                t.sensorId = QStringLiteral("SURF_RDR");
                t.sensorSource = QStringLiteral("NMEA-0183 TTM");
                t.status = QStringLiteral("TRACKING");
                t.sensorEnabled = true;
                t.behaviorMode = QStringLiteral("AUTO");
                t.activeTactic = QStringLiteral("CRUISE");
                t.baseSpeed = t.speed;
                t.targetCourse = t.course;
                t.targetSpeed = t.speed;
                t.tacticTimer = 0.0;
                t.emconTimer = 0.0;
                t.ageSeconds = 0.0;
                t.trailTimer = 0.0;
                t.detectedTime = QDateTime::currentDateTimeUtc().toString(QStringLiteral("HH:mm:ssZ"));
                t.lastUpdateTime = t.detectedTime;
                m_tracks->upsertExternalTrack(t);
                ++okCount;
            }
        } else if (trimmed.contains("RMC")) {
            NmeaRmcRecord rmc;
            if (NmeaParser::parseRmc(trimmed, &rmc, &lastErr) && rmc.valid) {
                m_ownShip->setPosition(rmc.latitude, rmc.longitude);
                m_ownShip->setCourse(rmc.courseDeg);
                m_ownShip->setSpeed(rmc.speedKnots);
                ++okCount;
            }
        }
    }

    if (okCount == 0) {
        m_lastDecodeStatus = QStringLiteral("DROPPED NMEA: %1").arg(lastErr);
        appendLog(QStringLiteral("[%1] NMEA error: %2").arg(tag, lastErr));
        return false;
    }

    m_lastDecodeStatus = QStringLiteral("NMEA-0183 OK (%1 msg)").arg(okCount);
    appendLog(QStringLiteral("[%1] Decoded NMEA-0183 (%2 msg)").arg(tag).arg(okCount));
    return true;
}

bool ProtocolManager::handleBinary(const QByteArray &packet, const QString &tag)
{
    CustomBinaryTrackMsg bin;
    QString err;
    if (!BinaryMessageParser::decodeTrackFrame(packet, &bin, &err)) {
        m_lastDecodeStatus = QStringLiteral("DROPPED BINARY: %1").arg(err);
        appendLog(QStringLiteral("[%1] Binary error: %2").arg(tag, err));
        return false;
    }

    TrackItem t;
    t.trackId = QStringLiteral("%1").arg(bin.trackNumber, 4, 10, QLatin1Char('0'));
    t.uid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    t.category = bin.category;
    t.allegiance = bin.allegiance;
    t.classification = QStringLiteral("Binary Sensor Report");
    t.bearing = bin.bearingDeg;
    t.range = bin.rangeNM;
    CoordinateEngine::bearingRangeToLatLon(m_ownShip->latitude(), m_ownShip->longitude(),
                                           t.bearing, t.range, &t.latitude, &t.longitude);
    t.altitudeOrDepth = (t.category == QLatin1String("SUB")) ? -150.0 : ((t.category == QLatin1String("AIR")) ? 4000.0 : 0.0);
    t.altitudeDepthText = TrackModel::formatAltDepth(t.category, t.altitudeOrDepth);
    t.course = bin.courseDeg;
    t.speed = bin.speedKnots;
    t.quality = bin.quality;
    t.sensorId = bin.sensorId.isEmpty() ? QStringLiteral("HULL_SNR") : bin.sensorId;
    t.sensorSource = QStringLiteral("BIN (%1)").arg(t.sensorId);
    t.status = QStringLiteral("TRACKING");
    t.sensorEnabled = true;
    t.behaviorMode = QStringLiteral("AUTO");
    t.activeTactic = QStringLiteral("CRUISE");
    t.baseSpeed = t.speed;
    t.targetCourse = t.course;
    t.targetSpeed = t.speed;
    t.tacticTimer = 0.0;
    t.emconTimer = 0.0;
    t.ageSeconds = 0.0;
    t.trailTimer = 0.0;
    t.detectedTime = QDateTime::currentDateTimeUtc().toString(QStringLiteral("HH:mm:ssZ"));
    t.lastUpdateTime = t.detectedTime;
    m_tracks->upsertExternalTrack(t);

    m_lastDecodeStatus = QStringLiteral("BINARY CRC OK (TRK %1)").arg(t.trackId);
    appendLog(QStringLiteral("[%1] Decoded Custom Binary TRK %2").arg(tag, t.trackId));
    return true;
}
