#ifndef COORDINATEENGINE_H
#define COORDINATEENGINE_H

#include <QPointF>
#include <QString>

/**
 * @brief Provides geodetic, relative bearing/range, CPA/TCPA, and PPI projection math.
 */
class CoordinateEngine
{
public:
    static constexpr double EarthRadiusNM = 3440.065;

    static double normalizeAngle360(double deg);

    static void latLonToBearingRange(double lat1Deg, double lon1Deg,
                                     double lat2Deg, double lon2Deg,
                                     double *bearingDeg, double *rangeNM);

    static void bearingRangeToLatLon(double lat1Deg, double lon1Deg,
                                     double bearingDeg, double rangeNM,
                                     double *lat2Deg, double *lon2Deg);

    static void advanceLatLon(double latDeg, double lonDeg,
                              double courseDeg, double speedKnots,
                              double dtSeconds,
                              double *newLatDeg, double *newLonDeg);

    static void computeCpaTcpa(double ownLatDeg, double ownLonDeg,
                               double ownCourseDeg, double ownSpeedKnots,
                               double tgtLatDeg, double tgtLonDeg,
                               double tgtCourseDeg, double tgtSpeedKnots,
                               double *cpaNM, double *tcpaMinutes, bool *validTcpa);

    static QPointF bearingRangeToScreen(double bearingDeg, double rangeNM,
                                        double maxRangeNM, double scopeRadiusPx,
                                        bool northUp, double ownCourseDeg);

    static void screenToBearingRange(double dxPx, double dyPx,
                                     double maxRangeNM, double scopeRadiusPx,
                                     bool northUp, double ownCourseDeg,
                                     double *bearingDeg, double *rangeNM);

    static QString formatLatitude(double latDeg);
    static QString formatLongitude(double lonDeg);

    static bool parseLatitude(const QString &text, double *latDeg);
    static bool parseLongitude(const QString &text, double *lonDeg);
};

#endif // COORDINATEENGINE_H
