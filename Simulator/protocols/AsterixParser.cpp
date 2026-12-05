#include "AsterixParser.h"

#include <QtEndian>
#include <QtMath>

namespace {
bool readU16BE(const QByteArray &buf, int &offset, quint16 *out)
{
    if (offset + 2 > buf.size())
        return false;
    *out = qFromBigEndian<quint16>(reinterpret_cast<const uchar *>(buf.constData() + offset));
    offset += 2;
    return true;
}

bool readU24BE(const QByteArray &buf, int &offset, quint32 *out)
{
    if (offset + 3 > buf.size())
        return false;
    const auto *p = reinterpret_cast<const uchar *>(buf.constData() + offset);
    *out = (static_cast<quint32>(p[0]) << 16) | (static_cast<quint32>(p[1]) << 8) | static_cast<quint32>(p[2]);
    offset += 3;
    return true;
}

bool skipFxItem(const QByteArray &buf, int &offset)
{
    while (offset < buf.size()) {
        const quint8 b = static_cast<quint8>(buf.at(offset++));
        if ((b & 0x01) == 0)
            return true;
    }
    return false;
}
} // namespace

bool AsterixParser::decodeCat048Block(const QByteArray &packet,
                                      QVector<AsterixCat048Record> *recordsOut,
                                      QString *errorOut)
{
    if (!recordsOut)
        return false;
    recordsOut->clear();

    if (packet.size() < 4) {
        if (errorOut) *errorOut = QStringLiteral("ASTERIX block too short.");
        return false;
    }

    const quint8 cat = static_cast<quint8>(packet.at(0));
    if (cat != 48) {
        if (errorOut) *errorOut = QStringLiteral("Unsupported ASTERIX category %1 (expected 48).").arg(cat);
        return false;
    }

    const quint16 blockLen = qFromBigEndian<quint16>(reinterpret_cast<const uchar *>(packet.constData() + 1));
    if (blockLen < 4 || blockLen > packet.size()) {
        if (errorOut) *errorOut = QStringLiteral("Invalid ASTERIX block length %1 (packet %2 bytes).").arg(blockLen).arg(packet.size());
        return false;
    }

    int offset = 3;
    while (offset < blockLen) {
        QVector<quint8> fspec;
        bool hasFx = true;
        while (hasFx) {
            if (offset >= blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated ASTERIX FSPEC.");
                return false;
            }
            const quint8 octet = static_cast<quint8>(packet.at(offset++));
            fspec.append(octet);
            hasFx = (octet & 0x01) != 0;
            if (fspec.size() > 4) {
                if (errorOut) *errorOut = QStringLiteral("Unsupported ASTERIX FSPEC length.");
                return false;
            }
        }

        auto hasFrn = [&fspec](int frn1Based) -> bool {
            const int octetIdx = (frn1Based - 1) / 7;
            const int bitPos = 7 - ((frn1Based - 1) % 7);
            if (octetIdx >= fspec.size())
                return false;
            return (fspec.at(octetIdx) & (1 << bitPos)) != 0;
        };

        AsterixCat048Record rec;

        // FRN 1: I048/010 Data Source Identifier (2 bytes)
        if (hasFrn(1)) {
            if (offset + 2 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/010.");
                return false;
            }
            rec.sac = static_cast<quint8>(packet.at(offset++));
            rec.sic = static_cast<quint8>(packet.at(offset++));
        }

        // FRN 2: I048/140 Time of Day (3 bytes, 1/128 s)
        if (hasFrn(2)) {
            quint32 rawTod = 0;
            if (!readU24BE(packet, offset, &rawTod) || offset > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/140.");
                return false;
            }
            rec.timeOfDaySeconds = static_cast<double>(rawTod) / 128.0;
        }

        // FRN 3: I048/020 Target Report Descriptor (1+ bytes FX)
        if (hasFrn(3)) {
            if (!skipFxItem(packet, offset) || offset > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/020.");
                return false;
            }
        }

        // FRN 4: I048/040 Measured Position in Polar Coordinates (4 bytes)
        if (hasFrn(4)) {
            quint16 rhoRaw = 0;
            quint16 thetaRaw = 0;
            if (!readU16BE(packet, offset, &rhoRaw) || !readU16BE(packet, offset, &thetaRaw) || offset > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/040.");
                return false;
            }
            rec.hasPosition = true;
            rec.rhoNM = static_cast<double>(rhoRaw) / 256.0;
            rec.thetaDeg = (static_cast<double>(thetaRaw) * 360.0) / 65536.0;
        }

        // FRN 5: I048/070 Mode-3/A Code (2 bytes)
        if (hasFrn(5)) {
            if (offset + 2 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/070.");
                return false;
            }
            offset += 2;
        }

        // FRN 6: I048/090 Flight Level (2 bytes)
        if (hasFrn(6)) {
            if (offset + 2 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/090.");
                return false;
            }
            offset += 2;
        }

        // FRN 7: I048/130 Radar Plot Characteristics (unsupported subfields if set -> bail safely)
        if (hasFrn(7)) {
            if (errorOut) *errorOut = QStringLiteral("I048/130 compound item not decoded in this profile.");
            return false;
        }

        // FRN 8: I048/220 Aircraft Address (3 bytes)
        if (hasFrn(8)) {
            if (offset + 3 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/220.");
                return false;
            }
            offset += 3;
        }

        // FRN 9: I048/240 Aircraft Identification (6 bytes)
        if (hasFrn(9)) {
            if (offset + 6 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/240.");
                return false;
            }
            offset += 6;
        }

        // FRN 10: I048/250 Mode S MB Data (1 + 8*REP bytes)
        if (hasFrn(10)) {
            if (offset >= blockLen) return false;
            const int rep = static_cast<quint8>(packet.at(offset++));
            if (offset + rep * 8 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/250.");
                return false;
            }
            offset += rep * 8;
        }

        // FRN 11: I048/161 Track Number (2 bytes)
        if (hasFrn(11)) {
            quint16 trkRaw = 0;
            if (!readU16BE(packet, offset, &trkRaw) || offset > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/161.");
                return false;
            }
            rec.hasTrackNumber = true;
            rec.trackNumber = trkRaw & 0x0FFF;
        }

        // FRN 12: I048/042 Calculated Position Cartesian (4 bytes)
        if (hasFrn(12)) {
            if (offset + 4 > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/042.");
                return false;
            }
            offset += 4;
        }

        // FRN 13: I048/200 Calculated Track Velocity in Polar Coordinates (4 bytes)
        if (hasFrn(13)) {
            quint16 spdRaw = 0;
            quint16 hdgRaw = 0;
            if (!readU16BE(packet, offset, &spdRaw) || !readU16BE(packet, offset, &hdgRaw) || offset > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/200.");
                return false;
            }
            rec.hasVelocity = true;
            // Groundspeed LSB = 2^-14 NM/s -> knots = NM/s * 3600
            const double nmPerSec = static_cast<double>(spdRaw) / 16384.0;
            rec.groundSpeedKnots = nmPerSec * 3600.0;
            rec.headingDeg = (static_cast<double>(hdgRaw) * 360.0) / 65536.0;
        }

        // FRN 14: I048/170 Track Status (1+ bytes FX)
        if (hasFrn(14)) {
            if (!skipFxItem(packet, offset) || offset > blockLen) {
                if (errorOut) *errorOut = QStringLiteral("Truncated I048/170.");
                return false;
            }
        }

        recordsOut->append(rec);
    }

    return !recordsOut->isEmpty();
}

QByteArray AsterixParser::encodeCat048Record(const AsterixCat048Record &rec)
{
    QByteArray payload;

    // FSPEC1: FRN1 (010), FRN2 (140), FRN3 (020), FRN4 (040), plus FX
    quint8 fspec1 = 0x80 | 0x40 | 0x20 | 0x10;
    quint8 fspec2 = 0x00;
    if (rec.hasTrackNumber) fspec2 |= 0x10; // FRN 11
    if (rec.hasVelocity) fspec2 |= 0x04;    // FRN 13
    if (fspec2 != 0)
        fspec1 |= 0x01; // FX

    payload.append(static_cast<char>(fspec1));
    if (fspec2 != 0)
        payload.append(static_cast<char>(fspec2));

    // I048/010: SAC, SIC
    payload.append(static_cast<char>(rec.sac));
    payload.append(static_cast<char>(rec.sic));

    // I048/140: ToD (3 bytes, 1/128 s)
    const quint32 todRaw = static_cast<quint32>(qRound64(rec.timeOfDaySeconds * 128.0)) & 0xFFFFFF;
    payload.append(static_cast<char>((todRaw >> 16) & 0xFF));
    payload.append(static_cast<char>((todRaw >> 8) & 0xFF));
    payload.append(static_cast<char>(todRaw & 0xFF));

    // I048/020: Target Report Descriptor (1 byte, TYP=010 PSR+SSR, no FX)
    payload.append(static_cast<char>(0x40));

    // I048/040: Polar Position (RHO 1/256 NM, THETA 360/65536 deg)
    const quint16 rhoRaw = static_cast<quint16>(qBound(0, qRound(rec.rhoNM * 256.0), 65535));
    const quint16 thetaRaw = static_cast<quint16>(qRound((rec.thetaDeg / 360.0) * 65536.0)) & 0xFFFF;
    char u16Buf[2];
    qToBigEndian(rhoRaw, reinterpret_cast<uchar *>(u16Buf));
    payload.append(u16Buf, 2);
    qToBigEndian(thetaRaw, reinterpret_cast<uchar *>(u16Buf));
    payload.append(u16Buf, 2);

    // I048/161: Track Number
    if (rec.hasTrackNumber) {
        const quint16 trk = rec.trackNumber & 0x0FFF;
        qToBigEndian(trk, reinterpret_cast<uchar *>(u16Buf));
        payload.append(u16Buf, 2);
    }

    // I048/200: Polar Track Velocity
    if (rec.hasVelocity) {
        const double nmPerSec = rec.groundSpeedKnots / 3600.0;
        const quint16 spdRaw = static_cast<quint16>(qBound(0, qRound(nmPerSec * 16384.0), 65535));
        const quint16 hdgRaw = static_cast<quint16>(qRound((rec.headingDeg / 360.0) * 65536.0)) & 0xFFFF;
        qToBigEndian(spdRaw, reinterpret_cast<uchar *>(u16Buf));
        payload.append(u16Buf, 2);
        qToBigEndian(hdgRaw, reinterpret_cast<uchar *>(u16Buf));
        payload.append(u16Buf, 2);
    }

    QByteArray block;
    const quint16 totalLen = static_cast<quint16>(3 + payload.size());
    block.append(static_cast<char>(48)); // CAT 048
    char lenBuf[2];
    qToBigEndian(totalLen, reinterpret_cast<uchar *>(lenBuf));
    block.append(lenBuf, 2);
    block.append(payload);
    return block;
}
