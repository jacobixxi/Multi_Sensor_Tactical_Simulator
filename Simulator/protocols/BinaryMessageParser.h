#ifndef BINARYMESSAGEPARSER_H
#define BINARYMESSAGEPARSER_H

#include <QByteArray>
#include <QString>

/**
 * @brief Explicitly specified internal simulation binary frame for custom sensor adapters.
 *
 * Frame layout (big-endian, 36 bytes):
 * - [0..1]   Magic: 0xAE51
 * - [2]      Version: 0x01
 * - [3]      Message Type: 0x01 = Track Report
 * - [4..5]   Track ID (uint16)
 * - [6]      Category (0=SRF, 1=AIR, 2=SUB)
 * - [7]      Allegiance (0=UNK, 1=FRD, 2=HST, 3=NEU)
 * - [8..11]  Bearing * 1000 (uint32)
 * - [12..15] Range NM * 1000 (uint32)
 * - [16..19] Course * 1000 (uint32)
 * - [20..23] Speed Knots * 100 (uint32)
 * - [24..25] Quality 0..100 (uint16)
 * - [26..33] Sensor tag (8 ASCII bytes, zero-padded)
 * - [34..35] CRC-16/CCITT over bytes [0..33]
 */
struct CustomBinaryTrackMsg
{
    quint16 trackNumber = 0;
    QString category;
    QString allegiance;
    double bearingDeg = 0.0;
    double rangeNM = 0.0;
    double courseDeg = 0.0;
    double speedKnots = 0.0;
    quint16 quality = 90;
    QString sensorId;
};

class BinaryMessageParser
{
public:
    static constexpr quint16 Magic = 0xAE51;
    static constexpr int FrameSize = 36;

    static quint16 crc16Ccitt(const char *data, int len);
    static bool decodeTrackFrame(const QByteArray &packet, CustomBinaryTrackMsg *out, QString *errorOut = nullptr);
    static QByteArray encodeTrackFrame(const CustomBinaryTrackMsg &msg);
};

#endif // BINARYMESSAGEPARSER_H
