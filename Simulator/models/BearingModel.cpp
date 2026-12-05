#include "BearingModel.h"
#include "TrackModel.h"
#include "core/CoordinateEngine.h"

#include <QtMath>
#include <cmath>

BearingModel::BearingModel(QObject *parent)
    : QAbstractListModel(parent)
    , m_nextId(1)
{
}

int BearingModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_bearings.size();
}

QVariant BearingModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_bearings.size())
        return QVariant();

    const BearingLineItem &b = m_bearings.at(index.row());
    switch (role) {
    case IdRole: return b.id;
    case BearingRole: return b.bearingDeg;
    case AllegianceRole: return b.allegiance;
    case ColorHexRole: return b.colorHex;
    case LabelRole: return b.label;
    case OriginLatRole: return b.originLat;
    case OriginLonRole: return b.originLon;
    case FromTrackRole: return b.fromTrack;
    default: return QVariant();
    }
}

QHash<int, QByteArray> BearingModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "lobId";
    roles[BearingRole] = "bearingDeg";
    roles[AllegianceRole] = "allegiance";
    roles[ColorHexRole] = "colorHex";
    roles[LabelRole] = "label";
    roles[OriginLatRole] = "originLat";
    roles[OriginLonRole] = "originLon";
    roles[FromTrackRole] = "fromTrack";
    return roles;
}

QVariantList BearingModel::intersections() const
{
    return m_intersections;
}

QString BearingModel::selectedBearingId() const
{
    return m_selectedBearingId;
}

void BearingModel::setSelectedBearingId(const QString &lobId)
{
    if (m_selectedBearingId == lobId)
        return;
    m_selectedBearingId = lobId;
    emit selectedBearingChanged();
}

QVariantMap BearingModel::selectedBearing() const
{
    if (m_selectedBearingId.isEmpty())
        return QVariantMap();
    for (const BearingLineItem &b : m_bearings) {
        if (b.id == m_selectedBearingId)
            return itemToMap(b);
    }
    return QVariantMap();
}

void BearingModel::addBearing(double bearingDeg,
                              const QString &allegiance,
                              const QString &colorHex,
                              const QString &label,
                              double originLat,
                              double originLon)
{
    const double normBrg = CoordinateEngine::normalizeAngle360(bearingDeg);
    const QString id = QStringLiteral("LOB-%1").arg(m_nextId++, 2, 10, QLatin1Char('0'));
    const QString cleanLbl = label.trimmed().isEmpty()
        ? QStringLiteral("LOB %1°").arg(qRound(normBrg) % 360, 3, 10, QLatin1Char('0'))
        : label.trimmed();

    QString hex = colorHex.trimmed();
    if (hex.isEmpty()) {
        if (allegiance == QLatin1String("HST")) hex = QStringLiteral("#FFB3AD");
        else if (allegiance == QLatin1String("FRD")) hex = QStringLiteral("#93CCFF");
        else if (allegiance == QLatin1String("NEU")) hex = QStringLiteral("#4EDEA3");
        else hex = QStringLiteral("#FFB95F");
    }

    const int row = m_bearings.size();
    beginInsertRows(QModelIndex(), row, row);
    m_bearings.append({id, normBrg, allegiance, hex, cleanLbl, originLat, originLon, false});
    endInsertRows();

    recomputeIntersections(originLat, originLon);
}

bool BearingModel::removeBearing(int index)
{
    if (index < 0 || index >= m_bearings.size())
        return false;

    const QString removedId = m_bearings.at(index).id;
    beginRemoveRows(QModelIndex(), index, index);
    const double lat = m_bearings.at(index).originLat;
    const double lon = m_bearings.at(index).originLon;
    m_bearings.removeAt(index);
    endRemoveRows();

    if (m_selectedBearingId == removedId) {
        m_selectedBearingId.clear();
        emit selectedBearingChanged();
    }
    recomputeIntersections(lat, lon);
    return true;
}

bool BearingModel::removeBearingById(const QString &lobId)
{
    for (int i = 0; i < m_bearings.size(); ++i) {
        if (m_bearings.at(i).id == lobId)
            return removeBearing(i);
    }
    return false;
}

void BearingModel::clearBearings()
{
    if (m_bearings.isEmpty())
        return;

    beginResetModel();
    m_bearings.clear();
    m_intersections.clear();
    endResetModel();
    if (!m_selectedBearingId.isEmpty()) {
        m_selectedBearingId.clear();
        emit selectedBearingChanged();
    }
    emit bearingsChanged();
}

void BearingModel::recomputeIntersections(double ownLat, double ownLon)
{
    m_intersections.clear();

    // Compute forward ray intersections between LOBs plotted from distinct ship positions
    for (int i = 0; i < m_bearings.size(); ++i) {
        for (int j = i + 1; j < m_bearings.size(); ++j) {
            const BearingLineItem &a = m_bearings.at(i);
            const BearingLineItem &b = m_bearings.at(j);

            double brgAB = 0.0;
            double distAB = 0.0;
            CoordinateEngine::latLonToBearingRange(a.originLat, a.originLon, b.originLat, b.originLon, &brgAB, &distAB);
            if (distAB < 0.05)
                continue; // Same origin: rays only meet at origin

            // Local tangent plane (East x, North y in NM relative to ownLat/ownLon)
            double brgOA = 0.0, distOA = 0.0;
            double brgOB = 0.0, distOB = 0.0;
            CoordinateEngine::latLonToBearingRange(ownLat, ownLon, a.originLat, a.originLon, &brgOA, &distOA);
            CoordinateEngine::latLonToBearingRange(ownLat, ownLon, b.originLat, b.originLon, &brgOB, &distOB);

            const double ax = distOA * std::sin(qDegreesToRadians(brgOA));
            const double ay = distOA * std::cos(qDegreesToRadians(brgOA));
            const double bx = distOB * std::sin(qDegreesToRadians(brgOB));
            const double by = distOB * std::cos(qDegreesToRadians(brgOB));

            const double dax = std::sin(qDegreesToRadians(a.bearingDeg));
            const double day = std::cos(qDegreesToRadians(a.bearingDeg));
            const double dbx = std::sin(qDegreesToRadians(b.bearingDeg));
            const double dby = std::cos(qDegreesToRadians(b.bearingDeg));

            const double det = dax * (-dby) - day * (-dbx);
            if (std::abs(det) < 1e-4)
                continue; // Parallel

            const double dx = bx - ax;
            const double dy = by - ay;
            const double t = (dx * (-dby) - dy * (-dbx)) / det;
            const double u = (dax * dy - day * dx) / det;

            if (t > 0.1 && u > 0.1 && t < 500.0 && u < 500.0) {
                const double ix = ax + t * dax;
                const double iy = ay + t * day;
                const double fixRng = std::hypot(ix, iy);
                const double fixBrg = CoordinateEngine::normalizeAngle360(qRadiansToDegrees(std::atan2(ix, iy)));

                double fixLat = ownLat, fixLon = ownLon;
                CoordinateEngine::bearingRangeToLatLon(ownLat, ownLon, fixBrg, fixRng, &fixLat, &fixLon);

                QVariantMap fix;
                fix.insert(QStringLiteral("latitude"), fixLat);
                fix.insert(QStringLiteral("longitude"), fixLon);
                fix.insert(QStringLiteral("bearingDeg"), fixBrg);
                fix.insert(QStringLiteral("rangeNM"), fixRng);
                fix.insert(QStringLiteral("label"), QStringLiteral("FIX %1/%2").arg(a.id, b.id));
                m_intersections.append(fix);
            }
        }
    }

    emit bearingsChanged();
}

const QVector<BearingLineItem> &BearingModel::items() const
{
    return m_bearings;
}

QVariantMap BearingModel::itemToMap(const BearingLineItem &b) const
{
    QVariantMap m;
    m.insert(QStringLiteral("lobId"), b.id);
    m.insert(QStringLiteral("bearingDeg"), b.bearingDeg);
    m.insert(QStringLiteral("allegiance"), b.allegiance);
    m.insert(QStringLiteral("allegianceLabel"), TrackModel::allegianceFullLabel(b.allegiance));
    m.insert(QStringLiteral("colorHex"), b.colorHex);
    m.insert(QStringLiteral("label"), b.label);
    m.insert(QStringLiteral("originLat"), b.originLat);
    m.insert(QStringLiteral("originLon"), b.originLon);
    m.insert(QStringLiteral("originText"),
             CoordinateEngine::formatLatitude(b.originLat) + QLatin1Char(' ')
             + CoordinateEngine::formatLongitude(b.originLon));

    QString fixSummary = QStringLiteral("No cross-fix");
    for (const QVariant &v : m_intersections) {
        const QVariantMap fx = v.toMap();
        if (fx.value(QStringLiteral("label")).toString().contains(b.id)) {
            fixSummary = QStringLiteral("%1° / %2 NM")
                .arg(qRound(fx.value(QStringLiteral("bearingDeg")).toDouble()) % 360, 3, 10, QLatin1Char('0'))
                .arg(fx.value(QStringLiteral("rangeNM")).toDouble(), 0, 'f', 1);
            break;
        }
    }
    m.insert(QStringLiteral("fixText"), fixSummary);
    return m;
}
