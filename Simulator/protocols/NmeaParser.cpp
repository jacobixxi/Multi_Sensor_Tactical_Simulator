#include "NmeaParser.h"

#include <QStringList>
#include <QtMath>
#include <cmath>

quint8 NmeaParser::computeChecksum(const QByteArray &body)
{
    quint8 cs = 0;
    for (int i = 0; i < body.size(); ++i)
        cs ^= static_cast<quint8>(body.at(i));
    return cs;
}

bool NmeaParser::verifyChecksum(const QByteArray &sentence)
{
    const QByteArray trimmed = sentence.trimmed();
    if (!trimmed.startsWith('$') && !trimmed.startsWith('!'))
        return false;

    const int starIdx = trimmed.indexOf('*');
    if (starIdx < 2 || starIdx + 3 > trimmed.size())
        return false;

    const QByteArray body = trimmed.mid(1, starIdx - 1);
    const QByteArray hex = trimmed.mid(starIdx + 1, 2);
    bool ok = false;
    const quint8 expected = static_cast<quint8>(hex.toUInt(&ok, 16));
    if (!ok)
        return false;

    return computeChecksum(body) == expected;
}

bool NmeaParser::parseTtm(const QByteArray &sentence, NmeaTtmRecord *out, QString *errorOut)
{
    if (!out)
        return false;
    if (!verifyChecksum(sentence)) {
        if (errorOut) *errorOut = QStringLiteral("Invalid NMEA-0183 checksum.");
        return false;
    }

    const QByteArray trimmed = sentence.trimmed();
    const int starIdx = trimmed.indexOf('*');
    const QString body = QString::fromLatin1(trimmed.mid(1, starIdx - 1));
    const QStringList fields = body.split(QLatin1Char(','));

    if (fields.size() < 13 || (!fields.at(0).endsWith(QLatin1String("TTM")))) {
        if (errorOut) *errorOut = QStringLiteral("Not a valid NMEA TTM sentence.");
        return false;
    }

    bool ok1 = false, ok2 = false, ok3 = false;
    out->targetNumber = fields.at(1).toInt(&ok1);
    out->rangeNM = fields.at(2).toDouble(&ok2);
    out->bearingDeg = fields.at(3).toDouble(&ok3);
    if (!ok1 || !ok2 || !ok3) {
        if (errorOut) *errorOut = QStringLiteral("Malformed numeric fields in TTM.");
        return false;
    }

    out->speedKnots = fields.at(5).toDouble();
    out->courseDeg = fields.at(6).toDouble();
    out->cpaNM = fields.at(8).toDouble();
    out->tcpaMin = fields.at(9).toDouble();
    out->targetName = fields.at(11);
    out->status = fields.at(12);
    return true;
}

bool NmeaParser::parseRmc(const QByteArray &sentence, NmeaRmcRecord *out, QString *errorOut)
{
    if (!out)
        return false;
    if (!verifyChecksum(sentence)) {
        if (errorOut) *errorOut = QStringLiteral("Invalid NMEA-0183 checksum.");
        return false;
    }

    const QByteArray trimmed = sentence.trimmed();
    const int starIdx = trimmed.indexOf('*');
    const QString body = QString::fromLatin1(trimmed.mid(1, starIdx - 1));
    const QStringList fields = body.split(QLatin1Char(','));

    if (fields.size() < 9 || (!fields.at(0).endsWith(QLatin1String("RMC")))) {
        if (errorOut) *errorOut = QStringLiteral("Not a valid NMEA RMC sentence.");
        return false;
    }

    out->utcTime = fields.at(1);
    out->valid = (fields.at(2) == QLatin1String("A"));

    auto parseCoord = [](const QString &dm, const QString &hemi, bool isLat) -> double {
        const double raw = dm.toDouble();
        const int degDigits = isLat ? 2 : 3;
        Q_UNUSED(degDigits);
        const int deg = static_cast<int>(raw / 100.0);
        const double min = raw - deg * 100.0;
        double val = deg + min / 60.0;
        if (hemi == QLatin1String("S") || hemi == QLatin1String("W"))
            val = -val;
        return val;
    };

    out->latitude = parseCoord(fields.at(3), fields.at(4), true);
    out->longitude = parseCoord(fields.at(5), fields.at(6), false);
    out->speedKnots = fields.at(7).toDouble();
    out->courseDeg = fields.at(8).toDouble();
    return true;
}

QByteArray NmeaParser::encodeTtm(const NmeaTtmRecord &rec)
{
    const QString body = QStringLiteral("RATTM,%1,%2,%3,T,%4,%5,T,%6,%7,N,%8,%9,")
        .arg(rec.targetNumber, 2, 10, QLatin1Char('0'))
        .arg(rec.rangeNM, 0, 'f', 1)
        .arg(rec.bearingDeg, 5, 'f', 1, QLatin1Char('0'))
        .arg(rec.speedKnots, 0, 'f', 1)
        .arg(rec.courseDeg, 5, 'f', 1, QLatin1Char('0'))
        .arg(rec.cpaNM, 0, 'f', 1)
        .arg(rec.tcpaMin, 0, 'f', 1)
        .arg(rec.targetName)
        .arg(rec.status.isEmpty() ? QStringLiteral("T") : rec.status);

    const QByteArray bodyBytes = body.toLatin1();
    const quint8 cs = computeChecksum(bodyBytes);
    return QByteArray("$") + bodyBytes + QByteArray("*")
        + QByteArray::number(cs, 16).toUpper().rightJustified(2, '0') + QByteArray("\r\n");
}

QByteArray NmeaParser::encodeRmc(const NmeaRmcRecord &rec)
{
    auto fmtCoord = [](double deg, bool isLat) -> QString {
        const double absDeg = std::abs(deg);
        const int d = static_cast<int>(std::floor(absDeg));
        const double m = (absDeg - d) * 60.0;
        const double dm = d * 100.0 + m;
        return isLat
            ? QStringLiteral("%1").arg(dm, 7, 'f', 2, QLatin1Char('0'))
            : QStringLiteral("%1").arg(dm, 8, 'f', 2, QLatin1Char('0'));
    };

    const QString latH = rec.latitude >= 0.0 ? QStringLiteral("N") : QStringLiteral("S");
    const QString lonH = rec.longitude >= 0.0 ? QStringLiteral("E") : QStringLiteral("W");

    const QString body = QStringLiteral("GPRMC,%1,%2,%3,%4,%5,%6,%7,%8,051226,,")
        .arg(rec.utcTime)
        .arg(rec.valid ? QStringLiteral("A") : QStringLiteral("V"))
        .arg(fmtCoord(rec.latitude, true))
        .arg(latH)
        .arg(fmtCoord(rec.longitude, false))
        .arg(lonH)
        .arg(rec.speedKnots, 0, 'f', 1)
        .arg(rec.courseDeg, 5, 'f', 1, QLatin1Char('0'));

    const QByteArray bodyBytes = body.toLatin1();
    const quint8 cs = computeChecksum(bodyBytes);
    return QByteArray("$") + bodyBytes + QByteArray("*")
        + QByteArray::number(cs, 16).toUpper().rightJustified(2, '0') + QByteArray("\r\n");
}
