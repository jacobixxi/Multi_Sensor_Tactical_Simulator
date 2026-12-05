#ifndef TRACKMODEL_H
#define TRACKMODEL_H

#include <QAbstractListModel>
#include <QPointF>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>

struct TrackTrailPoint
{
    double latitude;
    double longitude;
};

struct TrackItem
{
    QString trackId;
    QString uid;
    QString category;        // AIR, SRF, SUB
    QString allegiance;      // HST, FRD, UNK, NEU
    QString classification;
    double latitude;
    double longitude;
    double altitudeOrDepth;  // meters (+ altitude, - depth)
    QString altitudeDepthText;
    double bearing;
    double range;
    double course;
    double speed;
    int quality;
    double cpaNM;
    double tcpaMin;
    bool validTcpa;
    QString cpaText;
    QString tcpaText;
    QString lastUpdateTime;
    QString detectedTime;
    QString sensorSource;
    QString sensorId;
    QString status;          // TRACKING, COASTING, LOST
    double ageSeconds;
    double trailTimer;
    bool sensorEnabled;
    QString behaviorMode;    // MANUAL, AUTO, ATTACK, ESCAPE, PATROL, ANOMALY
    QString activeTactic;    // CRUISE, INTERCEPT, EVADE, ZIG-ZAG, SURGE, LOITER, EMCON
    double baseSpeed;
    double targetCourse;
    double targetSpeed;
    double tacticTimer;
    double emconTimer;
    QVector<TrackTrailPoint> trail;
};

/**
 * @brief QAbstractListModel managing tactical radar/sonar/EW tracks.
 */
class TrackModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
    Q_PROPERTY(int visibleCount READ visibleCount NOTIFY countChanged)
    Q_PROPERTY(QString selectedTrackId READ selectedTrackId WRITE setSelectedTrackId NOTIFY selectedTrackChanged)
    Q_PROPERTY(QVariantMap selectedTrack READ selectedTrack NOTIFY selectedTrackChanged)

public:
    enum TrackRoles {
        TrackIdRole = Qt::UserRole + 1,
        UidRole,
        CategoryRole,
        AllegianceRole,
        AllegianceLabelRole,
        ClassificationRole,
        LatitudeRole,
        LongitudeRole,
        AltitudeDepthRole,
        AltitudeMetersRole,
        BearingRole,
        RangeRole,
        CourseRole,
        SpeedRole,
        QualityRole,
        CpaTextRole,
        TcpaTextRole,
        CpaNmRole,
        LastUpdateTimeRole,
        DetectedTimeRole,
        SensorSourceRole,
        SensorIdRole,
        StatusRole,
        VisibleRole,
        TrailRole,
        BehaviorModeRole,
        ActiveTacticRole
    };

    explicit TrackModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int visibleCount() const;
    QString selectedTrackId() const;
    void setSelectedTrackId(const QString &trackId);
    QVariantMap selectedTrack() const;
    Q_INVOKABLE QVariantMap getTrackAt(int row) const;

    const QVector<TrackItem> &items() const;
    QVector<TrackItem> &mutableItems();

    void replaceAllTracks(const QVector<TrackItem> &tracks);
    QString addTrack(const TrackItem &track);
    bool dropTrack(const QString &trackId);
    bool interrogateTrack(const QString &trackId);
    bool updateTrackKinematics(const QString &trackId, double courseDeg, double speedKnots);
    bool upsertExternalTrack(const TrackItem &incoming);

    void notifyAllUpdated();
    const TrackItem *findById(const QString &trackId) const;
    TrackItem *findMutableById(const QString &trackId);

    static QString allegianceFullLabel(const QString &code);
    static QString formatAltDepth(const QString &cat, double altMeters);

signals:
    void countChanged();
    void selectedTrackChanged();

private:
    QVariantMap itemToMap(const TrackItem &t) const;

    QVector<TrackItem> m_tracks;
    QString m_selectedTrackId;
};

#endif // TRACKMODEL_H
