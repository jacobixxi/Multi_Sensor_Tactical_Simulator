#ifndef ASTERIXPARSER_H
#define ASTERIXPARSER_H

#include <QByteArray>
#include <QString>
#include <QVector>

/**
 * @brief Decoded EUROCONTROL ASTERIX CAT 048 target report record.
 */
struct AsterixCat048Record
{
    quint8 sac = 0;
    quint8 sic = 0;
    double timeOfDaySeconds = 0.0;
    bool hasPosition = false;
    double rhoNM = 0.0;
    double thetaDeg = 0.0;
    bool hasTrackNumber = false;
    quint16 trackNumber = 0;
    bool hasVelocity = false;
    double groundSpeedKnots = 0.0;
    double headingDeg = 0.0;
};

/**
 * @brief Parser and encoder for EUROCONTROL ASTERIX data blocks (CAT 048).
 *
 * Implements published CAT 048 UAP framing:
 * - Block header: CAT (1 byte) + LEN (2 bytes big-endian)
 * - FSPEC with FX extension bits
 * - I048/010 (SAC/SIC), I048/140 (ToD 1/128 s), I048/020 (TRD),
 *   I048/040 (Polar RHO 1/256 NM, THETA 360/65536 deg),
 *   I048/161 (Track Number), I048/200 (Polar Groundspeed 2^-14 NM/s, Heading 360/65536 deg).
 */
class AsterixParser
{
public:
    static bool decodeCat048Block(const QByteArray &packet,
                                  QVector<AsterixCat048Record> *recordsOut,
                                  QString *errorOut = nullptr);

    static QByteArray encodeCat048Record(const AsterixCat048Record &rec);
};

#endif // ASTERIXPARSER_H
