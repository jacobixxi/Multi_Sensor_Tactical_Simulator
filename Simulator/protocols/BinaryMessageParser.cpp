#include "BinaryMessageParser.h"

#include <QtEndian>
#include <cstring>

quint16 BinaryMessageParser::crc16Ccitt(const char *data, int len)
{
    quint16 crc = 0xFFFF;
    for (int i = 0; i < len; ++i) {
        crc ^= static_cast<quint16>(static_cast<quint8>(data[i])) << 8;
        for (int b = 0; b < 8; ++b) {
            if (crc & 0x8000)
                crc = static_cast<quint16>((crc << 1) ^ 0x1021);
            else
                crc = static_cast<quint16>(crc << 1);
        }
    }
    return crc;
}

bool BinaryMessageParser::decodeTrackFrame(const QByteArray &packet, CustomBinaryTrackMsg *out, QString *errorOut)
{
    if (!out)
        return false;
    if (packet.size() != FrameSize) {
        if (errorOut) *errorOut = QStringLiteral("Invalid binary frame size %1 (expected %2).").arg(packet.size()).arg(FrameSize);
        return false;
    }

    const uchar *p = reinterpret_cast<const uchar *>(packet.constData());
    const quint16 magic = qFromBigEndian<quint16>(p);
    if (magic != Magic) {
        if (errorOut) *errorOut = QStringLiteral("Invalid binary magic header.");
        return false;
    }

    const quint8 version = p[2];
    const quint8 msgType = p[3];
    if (version != 1 || msgType != 1) {
        if (errorOut) *errorOut = QStringLiteral("Unsupported binary frame version/type.");
        return false;
    }

    const quint16 expectedCrc = qFromBigEndian<quint16>(p + 34);
    const quint16 actualCrc = crc16Ccitt(packet.constData(), 34);
    if (expectedCrc != actualCrc) {
        if (errorOut) *errorOut = QStringLiteral("Binary frame CRC mismatch.");
        return false;
    }

    out->trackNumber = qFromBigEndian<quint16>(p + 4);
    const quint8 catCode = p[6];
    out->category = (catCode == 1) ? QStringLiteral("AIR") : ((catCode == 2) ? QStringLiteral("SUB") : QStringLiteral("SRF"));

    const quint8 allCode = p[7];
    if (allCode == 1) out->allegiance = QStringLiteral("FRD");
    else if (allCode == 2) out->allegiance = QStringLiteral("HST");
    else if (allCode == 3) out->allegiance = QStringLiteral("NEU");
    else out->allegiance = QStringLiteral("UNK");

    out->bearingDeg = static_cast<double>(qFromBigEndian<quint32>(p + 8)) / 1000.0;
    out->rangeNM = static_cast<double>(qFromBigEndian<quint32>(p + 12)) / 1000.0;
    out->courseDeg = static_cast<double>(qFromBigEndian<quint32>(p + 16)) / 1000.0;
    out->speedKnots = static_cast<double>(qFromBigEndian<quint32>(p + 20)) / 100.0;
    out->quality = qFromBigEndian<quint16>(p + 24);
    out->sensorId = QString::fromLatin1(packet.constData() + 26, 8).trimmed().remove(QLatin1Char('\0'));
    return true;
}

QByteArray BinaryMessageParser::encodeTrackFrame(const CustomBinaryTrackMsg &msg)
{
    QByteArray buf(FrameSize, '\0');
    uchar *p = reinterpret_cast<uchar *>(buf.data());

    qToBigEndian(Magic, p);
    p[2] = 1;
    p[3] = 1;
    qToBigEndian(msg.trackNumber, p + 4);

    p[6] = (msg.category == QLatin1String("AIR")) ? 1 : ((msg.category == QLatin1String("SUB")) ? 2 : 0);
    if (msg.allegiance == QLatin1String("FRD")) p[7] = 1;
    else if (msg.allegiance == QLatin1String("HST")) p[7] = 2;
    else if (msg.allegiance == QLatin1String("NEU")) p[7] = 3;
    else p[7] = 0;

    qToBigEndian(static_cast<quint32>(qRound64(msg.bearingDeg * 1000.0)), p + 8);
    qToBigEndian(static_cast<quint32>(qRound64(msg.rangeNM * 1000.0)), p + 12);
    qToBigEndian(static_cast<quint32>(qRound64(msg.courseDeg * 1000.0)), p + 16);
    qToBigEndian(static_cast<quint32>(qRound64(msg.speedKnots * 100.0)), p + 20);
    qToBigEndian(msg.quality, p + 24);

    const QByteArray tag = msg.sensorId.toLatin1().left(8);
    std::memcpy(p + 26, tag.constData(), static_cast<size_t>(tag.size()));

    const quint16 crc = crc16Ccitt(buf.constData(), 34);
    qToBigEndian(crc, p + 34);
    return buf;
}
