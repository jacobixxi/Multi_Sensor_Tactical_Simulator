#include "OwnShipModel.h"
#include "core/CoordinateEngine.h"

OwnShipModel::OwnShipModel(QObject *parent)
    : QObject(parent)
    , m_name(QStringLiteral("DDG-104"))
    , m_latitude(36.0 + 48.4 / 60.0)
    , m_longitude(-(75.0 + 58.2 / 60.0))
    , m_course(42.0)
    , m_speed(18.5)
    , m_heading(42.0)
    , m_depth(QStringLiteral("9.5 m"))
{
}

QString OwnShipModel::name() const { return m_name; }

void OwnShipModel::setName(const QString &name)
{
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty() || m_name == trimmed)
        return;
    m_name = trimmed;
    emit ownShipChanged();
}

double OwnShipModel::latitude() const { return m_latitude; }
double OwnShipModel::longitude() const { return m_longitude; }

void OwnShipModel::setPosition(double latDeg, double lonDeg)
{
    m_latitude = qBound(-89.9, latDeg, 89.9);
    m_longitude = qBound(-180.0, lonDeg, 180.0);
    emit ownShipChanged();
}

QString OwnShipModel::formattedLatitude() const
{
    return CoordinateEngine::formatLatitude(m_latitude);
}

QString OwnShipModel::formattedLongitude() const
{
    return CoordinateEngine::formatLongitude(m_longitude);
}

double OwnShipModel::course() const { return m_course; }

void OwnShipModel::setCourse(double courseDeg)
{
    m_course = CoordinateEngine::normalizeAngle360(courseDeg);
    emit ownShipChanged();
}

double OwnShipModel::speed() const { return m_speed; }

void OwnShipModel::setSpeed(double speedKnots)
{
    m_speed = qBound(0.0, speedKnots, 80.0);
    emit ownShipChanged();
}

double OwnShipModel::heading() const { return m_heading; }

void OwnShipModel::setHeading(double headingDeg)
{
    m_heading = CoordinateEngine::normalizeAngle360(headingDeg);
    emit ownShipChanged();
}

QString OwnShipModel::depth() const { return m_depth; }

void OwnShipModel::setDepth(const QString &depthStr)
{
    const QString trimmed = depthStr.trimmed();
    if (!trimmed.isEmpty()) {
        m_depth = trimmed;
        emit ownShipChanged();
    }
}

void OwnShipModel::advancePosition(double simDtSeconds)
{
    if (m_speed <= 0.0 || simDtSeconds <= 0.0)
        return;
    double newLat = m_latitude;
    double newLon = m_longitude;
    CoordinateEngine::advanceLatLon(m_latitude, m_longitude, m_course, m_speed, simDtSeconds, &newLat, &newLon);
    m_latitude = newLat;
    m_longitude = newLon;
    emit ownShipChanged();
}

QString OwnShipModel::validateAndApply(const QString &name,
                                       const QString &latStr,
                                       const QString &lonStr,
                                       double courseDeg,
                                       double speedKnots,
                                       double headingDeg,
                                       const QString &depthStr)
{
    const QString cleanName = name.trimmed();
    if (cleanName.isEmpty())
        return QStringLiteral("Vessel name / hull ID cannot be empty.");

    double parsedLat = 0.0;
    if (!CoordinateEngine::parseLatitude(latStr, &parsedLat))
        return QStringLiteral("Invalid latitude. Use decimal (e.g. 36.807) or DDM (e.g. 36°48.4'N).");

    double parsedLon = 0.0;
    if (!CoordinateEngine::parseLongitude(lonStr, &parsedLon))
        return QStringLiteral("Invalid longitude. Use decimal (e.g. -75.970) or DDM (e.g. 075°58.2'W).");

    if (courseDeg < 0.0 || courseDeg >= 360.0)
        return QStringLiteral("Course must be between 0 and 359.9 degrees.");

    if (headingDeg < 0.0 || headingDeg >= 360.0)
        return QStringLiteral("Heading must be between 0 and 359.9 degrees.");

    if (speedKnots < 0.0 || speedKnots > 80.0)
        return QStringLiteral("Speed must be between 0 and 80 knots.");

    m_name = cleanName;
    m_latitude = parsedLat;
    m_longitude = parsedLon;
    m_course = CoordinateEngine::normalizeAngle360(courseDeg);
    m_speed = speedKnots;
    m_heading = CoordinateEngine::normalizeAngle360(headingDeg);
    if (!depthStr.trimmed().isEmpty())
        m_depth = depthStr.trimmed();

    emit ownShipChanged();
    return QString();
}
