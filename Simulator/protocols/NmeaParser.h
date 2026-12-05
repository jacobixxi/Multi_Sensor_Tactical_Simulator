#ifndef NMEAPARSER_H
#define NMEAPARSER_H

#include <QByteArray>
#include <QString>

struct NmeaTtmRecord
{
    int targetNumber = 0;
    double rangeNM = 0.0;
    double bearingDeg = 0.0;
    double speedKnots = 0.0;
    double courseDeg = 0.0;
    double cpaNM = 0.0;
    double tcpaMin = 0.0;
    QString targetName;
    QString status; // L=Lost, Q=Query/Acq, T=Tracking
};

struct NmeaRmcRecord
{
    QString utcTime;
    bool valid = false;
    double latitude = 0.0;
    double longitude = 0.0;
    double speedKnots = 0.0;
    double courseDeg = 0.0;
};

/**
 * @brief NMEA 0183 sentence parser and encoder with XOR checksum validation ($RATTM, $GPRMC).
 */
class NmeaParser
{
public:
    static bool verifyChecksum(const QByteArray &sentence);
    static quint8 computeChecksum(const QByteArray &body);

    static bool parseTtm(const QByteArray &sentence, NmeaTtmRecord *out, QString *errorOut = nullptr);
    static bool parseRmc(const QByteArray &sentence, NmeaRmcRecord *out, QString *errorOut = nullptr);

    static QByteArray encodeTtm(const NmeaTtmRecord &rec);
    static QByteArray encodeRmc(const NmeaRmcRecord &rec);
};

#endif // NMEAPARSER_H
