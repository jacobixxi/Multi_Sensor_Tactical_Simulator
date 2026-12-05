#include "CoordinateEngine.h"

#include <QRegExp>
#include <QtMath>
#include <cmath>

namespace {
bool parseDdmOrDecimal(const QString &raw, bool isLat, double *outDeg)
{
    if (!outDeg)
        return false;

    const QString text = raw.trimmed().toUpper();
    if (text.isEmpty())
        return false;

    bool okDirect = false;
    const double directVal = text.toDouble(&okDirect);
    if (okDirect) {
        const double limit = isLat ? 90.0 : 180.0;
        if (directVal >= -limit && directVal <= limit) {
            *outDeg = directVal;
            return true;
        }
        return false;
    }

    // Matches formats like 36°48.4'N or 075°58.2'W or 36 48.4 N
    QRegExp rx(QStringLiteral("^\\s*(\\d{1,3})\\s*[°\\s]\\s*(\\d{1,2}(?:\\.\\d+)?)\\s*['′]?\\s*([NSEW])?\\s*$"));
    if (rx.indexIn(text) != -1) {
        const double deg = rx.cap(1).toDouble();
        const double min = rx.cap(2).toDouble();
        const QString hemi = rx.cap(3);
        if (min >= 60.0)
            return false;

        double val = deg + (min / 60.0);
        if (isLat) {
            if (hemi == QLatin1String("S"))
                val = -val;
            else if (!hemi.isEmpty() && hemi != QLatin1String("N"))
                return false;
            if (val < -90.0 || val > 90.0)
                return false;
        } else {
            if (hemi == QLatin1String("W"))
                val = -val;
            else if (!hemi.isEmpty() && hemi != QLatin1String("E"))
                return false;
            if (val < -180.0 || val > 180.0)
                return false;
        }
        *outDeg = val;
        return true;
    }

    return false;
}
} // namespace

double CoordinateEngine::normalizeAngle360(double deg)
{
    double res = std::fmod(deg, 360.0);
    if (res < 0.0)
        res += 360.0;
    if (res >= 360.0)
        res -= 360.0;
    return res;
}

void CoordinateEngine::latLonToBearingRange(double lat1Deg, double lon1Deg,
                                            double lat2Deg, double lon2Deg,
                                            double *bearingDeg, double *rangeNM)
{
    const double lat1 = qDegreesToRadians(lat1Deg);
    const double lon1 = qDegreesToRadians(lon1Deg);
    const double lat2 = qDegreesToRadians(lat2Deg);
    const double lon2 = qDegreesToRadians(lon2Deg);

    const double dLat = lat2 - lat1;
    const double dLon = lon2 - lon1;

    const double sinHalfDLat = std::sin(dLat * 0.5);
    const double sinHalfDLon = std::sin(dLon * 0.5);
    const double a = sinHalfDLat * sinHalfDLat
                   + std::cos(lat1) * std::cos(lat2) * sinHalfDLon * sinHalfDLon;
    const double c = 2.0 * std::atan2(std::sqrt(qBound(0.0, a, 1.0)),
                                      std::sqrt(qBound(0.0, 1.0 - a, 1.0)));

    if (rangeNM)
        *rangeNM = EarthRadiusNM * c;

    if (bearingDeg) {
        if (c < 1e-12) {
            *bearingDeg = 0.0;
        } else {
            const double y = std::sin(dLon) * std::cos(lat2);
            const double x = std::cos(lat1) * std::sin(lat2)
                           - std::sin(lat1) * std::cos(lat2) * std::cos(dLon);
            *bearingDeg = normalizeAngle360(qRadiansToDegrees(std::atan2(y, x)));
        }
    }
}

void CoordinateEngine::bearingRangeToLatLon(double lat1Deg, double lon1Deg,
                                            double bearingDeg, double rangeNM,
                                            double *lat2Deg, double *lon2Deg)
{
    const double lat1 = qDegreesToRadians(lat1Deg);
    const double lon1 = qDegreesToRadians(lon1Deg);
    const double brg = qDegreesToRadians(normalizeAngle360(bearingDeg));
    const double angularDist = qMax(0.0, rangeNM) / EarthRadiusNM;

    const double sinLat1 = std::sin(lat1);
    const double cosLat1 = std::cos(lat1);
    const double sinDist = std::sin(angularDist);
    const double cosDist = std::cos(angularDist);

    const double lat2 = std::asin(qBound(-1.0, sinLat1 * cosDist + cosLat1 * sinDist * std::cos(brg), 1.0));
    const double lon2 = lon1 + std::atan2(std::sin(brg) * sinDist * cosLat1,
                                          cosDist - sinLat1 * std::sin(lat2));

    if (lat2Deg)
        *lat2Deg = qRadiansToDegrees(lat2);
    if (lon2Deg) {
        double lon = qRadiansToDegrees(lon2);
        while (lon > 180.0) lon -= 360.0;
        while (lon < -180.0) lon += 360.0;
        *lon2Deg = lon;
    }
}

void CoordinateEngine::advanceLatLon(double latDeg, double lonDeg,
                                     double courseDeg, double speedKnots,
                                     double dtSeconds,
                                     double *newLatDeg, double *newLonDeg)
{
    if (speedKnots <= 0.0 || dtSeconds <= 0.0) {
        if (newLatDeg) *newLatDeg = latDeg;
        if (newLonDeg) *newLonDeg = lonDeg;
        return;
    }
    const double distNM = speedKnots * (dtSeconds / 3600.0);
    bearingRangeToLatLon(latDeg, lonDeg, courseDeg, distNM, newLatDeg, newLonDeg);
}

void CoordinateEngine::computeCpaTcpa(double ownLatDeg, double ownLonDeg,
                                      double ownCourseDeg, double ownSpeedKnots,
                                      double tgtLatDeg, double tgtLonDeg,
                                      double tgtCourseDeg, double tgtSpeedKnots,
                                      double *cpaNM, double *tcpaMinutes, bool *validTcpa)
{
    double brgDeg = 0.0;
    double rngNM = 0.0;
    latLonToBearingRange(ownLatDeg, ownLonDeg, tgtLatDeg, tgtLonDeg, &brgDeg, &rngNM);

    // Relative position vector (East = x, North = y) in NM
    const double brgRad = qDegreesToRadians(brgDeg);
    const double rx = rngNM * std::sin(brgRad);
    const double ry = rngNM * std::cos(brgRad);

    // Velocity vectors in NM / hour
    const double ownRad = qDegreesToRadians(ownCourseDeg);
    const double tgtRad = qDegreesToRadians(tgtCourseDeg);
    const double vOwnX = ownSpeedKnots * std::sin(ownRad);
    const double vOwnY = ownSpeedKnots * std::cos(ownRad);
    const double vTgtX = tgtSpeedKnots * std::sin(tgtRad);
    const double vTgtY = tgtSpeedKnots * std::cos(tgtRad);

    const double vx = vTgtX - vOwnX;
    const double vy = vTgtY - vOwnY;
    const double vSq = vx * vx + vy * vy;

    if (vSq < 1e-6) {
        if (cpaNM) *cpaNM = rngNM;
        if (tcpaMinutes) *tcpaMinutes = 0.0;
        if (validTcpa) *validTcpa = false;
        return;
    }

    const double tHours = -(rx * vx + ry * vy) / vSq;
    if (tHours <= 0.0) {
        if (cpaNM) *cpaNM = rngNM;
        if (tcpaMinutes) *tcpaMinutes = 0.0;
        if (validTcpa) *validTcpa = false;
        return;
    }

    const double cx = rx + vx * tHours;
    const double cy = ry + vy * tHours;
    if (cpaNM) *cpaNM = std::hypot(cx, cy);
    if (tcpaMinutes) *tcpaMinutes = tHours * 60.0;
    if (validTcpa) *validTcpa = true;
}

QPointF CoordinateEngine::bearingRangeToScreen(double bearingDeg, double rangeNM,
                                               double maxRangeNM, double scopeRadiusPx,
                                               bool northUp, double ownCourseDeg)
{
    const double safeMax = qMax(0.5, maxRangeNM);
    const double distPx = (rangeNM / safeMax) * scopeRadiusPx;
    const double brgOffset = northUp ? 0.0 : -ownCourseDeg;
    const double screenRad = qDegreesToRadians(bearingDeg + brgOffset - 90.0);
    return QPointF(std::cos(screenRad) * distPx, std::sin(screenRad) * distPx);
}

void CoordinateEngine::screenToBearingRange(double dxPx, double dyPx,
                                            double maxRangeNM, double scopeRadiusPx,
                                            bool northUp, double ownCourseDeg,
                                            double *bearingDeg, double *rangeNM)
{
    const double r = std::hypot(dxPx, dyPx);
    const double safeRadius = qMax(1.0, scopeRadiusPx);
    if (rangeNM)
        *rangeNM = (r / safeRadius) * maxRangeNM;

    if (bearingDeg) {
        double deg = qRadiansToDegrees(std::atan2(dyPx, dxPx)) + 90.0;
        if (!northUp)
            deg += ownCourseDeg;
        *bearingDeg = normalizeAngle360(deg);
    }
}

QString CoordinateEngine::formatLatitude(double latDeg)
{
    const QChar hemi = (latDeg >= 0.0) ? QLatin1Char('N') : QLatin1Char('S');
    const double absVal = std::abs(latDeg);
    int deg = static_cast<int>(std::floor(absVal));
    double min = (absVal - deg) * 60.0;
    if (min >= 59.95) {
        min = 0.0;
        ++deg;
    }
    return QStringLiteral("%1°%2'%3")
        .arg(deg, 2, 10, QLatin1Char('0'))
        .arg(min, 4, 'f', 1, QLatin1Char('0'))
        .arg(hemi);
}

QString CoordinateEngine::formatLongitude(double lonDeg)
{
    const QChar hemi = (lonDeg >= 0.0) ? QLatin1Char('E') : QLatin1Char('W');
    const double absVal = std::abs(lonDeg);
    int deg = static_cast<int>(std::floor(absVal));
    double min = (absVal - deg) * 60.0;
    if (min >= 59.95) {
        min = 0.0;
        ++deg;
    }
    return QStringLiteral("%1°%2'%3")
        .arg(deg, 3, 10, QLatin1Char('0'))
        .arg(min, 4, 'f', 1, QLatin1Char('0'))
        .arg(hemi);
}

bool CoordinateEngine::parseLatitude(const QString &text, double *latDeg)
{
    return parseDdmOrDecimal(text, true, latDeg);
}

bool CoordinateEngine::parseLongitude(const QString &text, double *lonDeg)
{
    return parseDdmOrDecimal(text, false, lonDeg);
}
