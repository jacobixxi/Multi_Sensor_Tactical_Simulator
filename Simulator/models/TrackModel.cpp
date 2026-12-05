#include "TrackModel.h"

#include <QUuid>

TrackModel::TrackModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int TrackModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_tracks.size();
}

QVariant TrackModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_tracks.size())
        return QVariant();

    const TrackItem &t = m_tracks.at(index.row());
    switch (role) {
    case TrackIdRole: return t.trackId;
    case UidRole: return t.uid;
    case CategoryRole: return t.category;
    case AllegianceRole: return t.allegiance;
    case AllegianceLabelRole: return allegianceFullLabel(t.allegiance);
    case ClassificationRole: return t.classification;
    case LatitudeRole: return t.latitude;
    case LongitudeRole: return t.longitude;
    case AltitudeDepthRole: return t.altitudeDepthText;
    case AltitudeMetersRole: return t.altitudeOrDepth;
    case BearingRole: return t.bearing;
    case RangeRole: return t.range;
    case CourseRole: return t.course;
    case SpeedRole: return t.speed;
    case QualityRole: return t.quality;
    case CpaTextRole: return t.cpaText;
    case TcpaTextRole: return t.tcpaText;
    case CpaNmRole: return t.cpaNM;
    case LastUpdateTimeRole: return t.lastUpdateTime;
    case DetectedTimeRole: return t.detectedTime;
    case SensorSourceRole: return t.sensorSource;
    case SensorIdRole: return t.sensorId;
    case StatusRole: return t.status;
    case VisibleRole: return t.sensorEnabled && t.status != QLatin1String("LOST");
    case BehaviorModeRole: return t.behaviorMode;
    case ActiveTacticRole: return t.activeTactic;
    case TrailRole: {
        QVariantList list;
        for (const TrackTrailPoint &pt : t.trail) {
            QVariantMap m;
            m.insert(QStringLiteral("lat"), pt.latitude);
            m.insert(QStringLiteral("lon"), pt.longitude);
            list.append(m);
        }
        return list;
    }
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> TrackModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TrackIdRole] = "trackId";
    roles[UidRole] = "uid";
    roles[CategoryRole] = "category";
    roles[AllegianceRole] = "allegiance";
    roles[AllegianceLabelRole] = "allegianceLabel";
    roles[ClassificationRole] = "classification";
    roles[LatitudeRole] = "latitude";
    roles[LongitudeRole] = "longitude";
    roles[AltitudeDepthRole] = "altitudeDepth";
    roles[AltitudeMetersRole] = "altitudeMeters";
    roles[BearingRole] = "bearing";
    roles[RangeRole] = "range";
    roles[CourseRole] = "course";
    roles[SpeedRole] = "speed";
    roles[QualityRole] = "quality";
    roles[CpaTextRole] = "cpaText";
    roles[TcpaTextRole] = "tcpaText";
    roles[CpaNmRole] = "cpaNm";
    roles[LastUpdateTimeRole] = "lastUpdateTime";
    roles[DetectedTimeRole] = "detectedTime";
    roles[SensorSourceRole] = "sensorSource";
    roles[SensorIdRole] = "sensorId";
    roles[StatusRole] = "status";
    roles[VisibleRole] = "isVisible";
    roles[TrailRole] = "trail";
    roles[BehaviorModeRole] = "behaviorMode";
    roles[ActiveTacticRole] = "activeTactic";
    return roles;
}

int TrackModel::visibleCount() const
{
    int count = 0;
    for (const TrackItem &t : m_tracks) {
        if (t.sensorEnabled && t.status != QLatin1String("LOST"))
            ++count;
    }
    return count;
}

QString TrackModel::selectedTrackId() const
{
    return m_selectedTrackId;
}

void TrackModel::setSelectedTrackId(const QString &trackId)
{
    if (m_selectedTrackId == trackId)
        return;
    m_selectedTrackId = trackId;
    emit selectedTrackChanged();
}

QVariantMap TrackModel::selectedTrack() const
{
    if (m_selectedTrackId.isEmpty())
        return QVariantMap();
    const TrackItem *t = findById(m_selectedTrackId);
    return t ? itemToMap(*t) : QVariantMap();
}

QVariantMap TrackModel::getTrackAt(int row) const
{
    if (row < 0 || row >= m_tracks.size())
        return QVariantMap();
    return itemToMap(m_tracks.at(row));
}

const QVector<TrackItem> &TrackModel::items() const { return m_tracks; }
QVector<TrackItem> &TrackModel::mutableItems() { return m_tracks; }

void TrackModel::replaceAllTracks(const QVector<TrackItem> &tracks)
{
    beginResetModel();
    m_tracks = tracks;
    if (!m_tracks.isEmpty()) {
        if (!findById(m_selectedTrackId))
            m_selectedTrackId = m_tracks.first().trackId;
    } else {
        m_selectedTrackId.clear();
    }
    endResetModel();
    emit countChanged();
    emit selectedTrackChanged();
}

QString TrackModel::addTrack(const TrackItem &track)
{
    TrackItem item = track;
    if (item.uid.isEmpty())
        item.uid = QUuid::createUuid().toString(QUuid::WithoutBraces);

    beginInsertRows(QModelIndex(), 0, 0);
    m_tracks.prepend(item);
    endInsertRows();

    m_selectedTrackId = item.trackId;
    emit countChanged();
    emit selectedTrackChanged();
    return item.trackId;
}

bool TrackModel::dropTrack(const QString &trackId)
{
    for (int i = 0; i < m_tracks.size(); ++i) {
        if (m_tracks.at(i).trackId == trackId) {
            beginRemoveRows(QModelIndex(), i, i);
            m_tracks.removeAt(i);
            endRemoveRows();

            if (m_selectedTrackId == trackId) {
                m_selectedTrackId = m_tracks.isEmpty() ? QString() : m_tracks.first().trackId;
            }
            emit countChanged();
            emit selectedTrackChanged();
            return true;
        }
    }
    return false;
}

bool TrackModel::interrogateTrack(const QString &trackId)
{
    for (int i = 0; i < m_tracks.size(); ++i) {
        if (m_tracks.at(i).trackId == trackId) {
            TrackItem &t = m_tracks[i];
            if (t.allegiance == QLatin1String("UNK")) {
                t.allegiance = QStringLiteral("FRD");
                if (!t.sensorSource.contains(QLatin1String("IFF")))
                    t.sensorSource += QStringLiteral(" + IFF");
                t.quality = qMin(99, t.quality + 6);
                const QModelIndex idx = index(i);
                emit dataChanged(idx, idx);
                if (m_selectedTrackId == trackId)
                    emit selectedTrackChanged();
                return true;
            }
            return false;
        }
    }
    return false;
}

bool TrackModel::updateTrackKinematics(const QString &trackId, double courseDeg, double speedKnots)
{
    for (int i = 0; i < m_tracks.size(); ++i) {
        if (m_tracks.at(i).trackId == trackId) {
            m_tracks[i].course = courseDeg;
            m_tracks[i].speed = qMax(0.0, speedKnots);
            const QModelIndex idx = index(i);
            emit dataChanged(idx, idx);
            if (m_selectedTrackId == trackId)
                emit selectedTrackChanged();
            return true;
        }
    }
    return false;
}

bool TrackModel::upsertExternalTrack(const TrackItem &incoming)
{
    for (int i = 0; i < m_tracks.size(); ++i) {
        if (m_tracks.at(i).trackId == incoming.trackId) {
            TrackItem &dst = m_tracks[i];
            dst.latitude = incoming.latitude;
            dst.longitude = incoming.longitude;
            dst.course = incoming.course;
            dst.speed = incoming.speed;
            dst.allegiance = incoming.allegiance;
            dst.category = incoming.category;
            dst.classification = incoming.classification;
            dst.sensorSource = incoming.sensorSource;
            dst.sensorId = incoming.sensorId;
            dst.quality = incoming.quality;
            dst.lastUpdateTime = incoming.lastUpdateTime;
            dst.status = QStringLiteral("TRACKING");
            dst.ageSeconds = 0.0;
            const QModelIndex idx = index(i);
            emit dataChanged(idx, idx);
            if (m_selectedTrackId == dst.trackId)
                emit selectedTrackChanged();
            return false;
        }
    }
    addTrack(incoming);
    return true;
}

void TrackModel::notifyAllUpdated()
{
    if (!m_tracks.isEmpty()) {
        emit dataChanged(index(0), index(m_tracks.size() - 1));
    }
    emit countChanged();
    emit selectedTrackChanged();
}

const TrackItem *TrackModel::findById(const QString &trackId) const
{
    for (const TrackItem &t : m_tracks) {
        if (t.trackId == trackId)
            return &t;
    }
    return nullptr;
}

TrackItem *TrackModel::findMutableById(const QString &trackId)
{
    for (int i = 0; i < m_tracks.size(); ++i) {
        if (m_tracks.at(i).trackId == trackId)
            return &m_tracks[i];
    }
    return nullptr;
}

QString TrackModel::allegianceFullLabel(const QString &code)
{
    if (code == QLatin1String("HST")) return QStringLiteral("HOSTILE");
    if (code == QLatin1String("FRD")) return QStringLiteral("FRIENDLY");
    if (code == QLatin1String("NEU")) return QStringLiteral("NEUTRAL");
    return QStringLiteral("UNKNOWN");
}

QString TrackModel::formatAltDepth(const QString &cat, double altMeters)
{
    if (cat == QLatin1String("AIR")) {
        const int ft = qRound(altMeters * 3.28084);
        return QStringLiteral("%1 ft").arg(ft);
    }
    if (cat == QLatin1String("SUB")) {
        return QStringLiteral("%1 m").arg(qRound(altMeters));
    }
    return QStringLiteral("0 ft (Surf)");
}

QVariantMap TrackModel::itemToMap(const TrackItem &t) const
{
    QVariantMap m;
    m.insert(QStringLiteral("trackId"), t.trackId);
    m.insert(QStringLiteral("uid"), t.uid);
    m.insert(QStringLiteral("category"), t.category);
    m.insert(QStringLiteral("allegiance"), t.allegiance);
    m.insert(QStringLiteral("allegianceLabel"), allegianceFullLabel(t.allegiance));
    m.insert(QStringLiteral("classification"), t.classification);
    m.insert(QStringLiteral("latitude"), t.latitude);
    m.insert(QStringLiteral("longitude"), t.longitude);
    m.insert(QStringLiteral("altitudeDepth"), t.altitudeDepthText);
    m.insert(QStringLiteral("bearing"), t.bearing);
    m.insert(QStringLiteral("range"), t.range);
    m.insert(QStringLiteral("course"), t.course);
    m.insert(QStringLiteral("speed"), t.speed);
    m.insert(QStringLiteral("quality"), t.quality);
    m.insert(QStringLiteral("cpaText"), t.cpaText);
    m.insert(QStringLiteral("tcpaText"), t.tcpaText);
    m.insert(QStringLiteral("lastUpdateTime"), t.lastUpdateTime);
    m.insert(QStringLiteral("detectedTime"), t.detectedTime);
    m.insert(QStringLiteral("sensorSource"), t.sensorSource);
    m.insert(QStringLiteral("sensorId"), t.sensorId);
    m.insert(QStringLiteral("status"), t.status);
    m.insert(QStringLiteral("behaviorMode"), t.behaviorMode);
    m.insert(QStringLiteral("activeTactic"), t.activeTactic);
    m.insert(QStringLiteral("isVisible"), t.sensorEnabled && t.status != QLatin1String("LOST"));
    return m;
}
