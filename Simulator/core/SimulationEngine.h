#ifndef SIMULATIONENGINE_H
#define SIMULATIONENGINE_H

#include <QObject>
#include <QElapsedTimer>
#include <QPointF>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>

class BearingModel;
class ConfigurationManager;
class NetworkManager;
class OwnShipModel;
class ProtocolManager;
class RadarEngine;
class SensorModel;
class SettingsManager;
class SimulationClock;
class TrackModel;
class WeaponModel;

/**
 * @brief Master C++ simulation coordinator decoupled from QML rendering.
 */
class SimulationEngine : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int rangeExp READ rangeExp NOTIFY scopeConfigChanged)
    Q_PROPERTY(double maxRangeNM READ maxRangeNM NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool showLabels READ showLabels WRITE setShowLabels NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool showVectors READ showVectors WRITE setShowVectors NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool showBearings READ showBearings WRITE setShowBearings NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool showRings READ showRings WRITE setShowRings NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool showGrid READ showGrid WRITE setShowGrid NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool northUp READ northUp WRITE setNorthUp NOTIFY scopeConfigChanged)
    Q_PROPERTY(QString centeredTrackId READ centeredTrackId NOTIFY scopeConfigChanged)
    Q_PROPERTY(double targetScaleFactor READ targetScaleFactor NOTIFY scopeConfigChanged)
    Q_PROPERTY(bool ownShipSelected READ ownShipSelected NOTIFY selectionChanged)
    Q_PROPERTY(QString activeScenarioName READ activeScenarioName NOTIFY scenarioChanged)
    Q_PROPERTY(bool scenarioActive READ scenarioActive NOTIFY scenarioChanged)
    Q_PROPERTY(bool randomBehaviorEnabled READ randomBehaviorEnabled WRITE setRandomBehaviorEnabled NOTIFY behaviorChanged)
    Q_PROPERTY(QVariantMap behaviorSummary READ behaviorSummary NOTIFY behaviorChanged)
    Q_PROPERTY(int simRevision READ simRevision NOTIFY frameUpdated)

public:
    explicit SimulationEngine(QObject *parent = nullptr);

    SimulationClock *clock() const;
    RadarEngine *radar() const;
    OwnShipModel *ownShip() const;
    TrackModel *tracks() const;
    SensorModel *sensors() const;
    BearingModel *bearings() const;
    WeaponModel *weapons() const;
    SettingsManager *settings() const;
    ConfigurationManager *configuration() const;
    NetworkManager *network() const;
    ProtocolManager *protocols() const;

    int rangeExp() const;
    double maxRangeNM() const;
    bool showLabels() const;
    void setShowLabels(bool v);
    bool showVectors() const;
    void setShowVectors(bool v);
    bool showBearings() const;
    void setShowBearings(bool v);
    bool showRings() const;
    void setShowRings(bool v);
    bool showGrid() const;
    void setShowGrid(bool v);
    bool northUp() const;
    void setNorthUp(bool v);
    QString centeredTrackId() const;
    bool ownShipSelected() const;
    QString activeScenarioName() const;
    bool scenarioActive() const;
    bool randomBehaviorEnabled() const;
    void setRandomBehaviorEnabled(bool enabled);
    QVariantMap behaviorSummary() const;
    int simRevision() const;

    // Range controls (0.5 to 4096 NM in 2^n steps)
    Q_INVOKABLE void setRangeByExp(int exp);
    Q_INVOKABLE void setRangeScale(double rangeNM);
    Q_INVOKABLE void stepRange(int deltaExp);

    // Simulation playback
    Q_INVOKABLE void toggleSimRunning();
    Q_INVOKABLE void setSimSpeed(double speed);
    Q_INVOKABLE void startScenario();
    Q_INVOKABLE void stopScenario();

    // Ball Tab off-center target hooking
    Q_INVOKABLE void toggleBallTab(const QString &trackId);
    Q_INVOKABLE void resetCenter();

    // Track, Bearing & Own Ship hook actions
    Q_INVOKABLE void selectTrack(const QString &trackId);
    Q_INVOKABLE void selectBearing(const QString &lobId);
    Q_INVOKABLE void selectOwnShip();
    Q_INVOKABLE void clearSelection();
    Q_INVOKABLE void dropSelectedBearing();
    Q_INVOKABLE QVariantMap hitTestBearing(double dxPx, double dyPx, double scopeRadiusPx) const;
    Q_INVOKABLE void setTrackBehavior(const QString &trackId, const QString &behaviorMode);
    Q_INVOKABLE void randomizeAllBehaviors();
    Q_INVOKABLE void interrogateSelectedTrack();
    Q_INVOKABLE void dropSelectedTrack();
    Q_INVOKABLE QString injectTrack(const QString &category,
                                    const QString &allegiance,
                                    const QString &classification,
                                    const QString &sensorId,
                                    double bearingDeg,
                                    double rangeNM,
                                    double courseDeg,
                                    double speedKnots,
                                    double altitudeMeters = 0.0,
                                    int quality = 91);

    // Own Ship editor
    Q_INVOKABLE QString applyOwnShipEdit(const QString &name,
                                         const QString &latStr,
                                         const QString &lonStr,
                                         double courseDeg,
                                         double speedKnots,
                                         double headingDeg,
                                         const QString &depthStr,
                                         const QString &utcStr);

    // Bearing Sensor (AN/BRD-7) actions
    Q_INVOKABLE void plotBearing(double bearingDeg,
                                 const QString &allegiance,
                                 const QString &colorHex,
                                 const QString &label);
    Q_INVOKABLE void removeBearing(int index);
    Q_INVOKABLE void clearBearings();

    // Scenario management
    Q_INVOKABLE void loadPresetScenario(const QString &presetKey);
    Q_INVOKABLE bool loadSavedScenario(const QString &nameOrFile);
    Q_INVOKABLE QString saveScenario(const QString &name,
                                     const QString &description,
                                     const QVariantList &draftTracks,
                                     bool loadToPpi);
    Q_INVOKABLE bool deleteSavedScenario(const QString &nameOrFile);
    Q_INVOKABLE QVariantList exportActiveTracksForBuilder() const;

    // Coordinate projection helpers for QML rendering
    Q_INVOKABLE QPointF scopeCenterOffsetPx(double scopeRadiusPx) const;
    Q_INVOKABLE QPointF projectTrackPositionPx(int trackIndex, double scopeRadiusPx) const;
    Q_INVOKABLE QVariantList projectTrackTrailPx(int trackIndex, double scopeRadiusPx) const;
    Q_INVOKABLE QPointF projectLatLonPx(double latDeg, double lonDeg, double scopeRadiusPx) const;
    Q_INVOKABLE QString formatCursorBearingRange(double dxPx, double dyPx, double scopeRadiusPx) const;
    Q_INVOKABLE double targetScaleFactor() const;

signals:
    void scopeConfigChanged();
    void selectionChanged();
    void scenarioChanged();
    void behaviorChanged();
    void frameUpdated();

private slots:
    void onSimulationTick();

private:
    void recomputeAllTrackGeometries(double simDtSeconds);
    void updateTrackBehaviorAI(struct TrackItem &t, double ownLat, double ownLon, double simDtSeconds);
    QString pickRandomStrategyForAllegiance(const QString &allegiance) const;
    void loadTrackMaps(const QVariantList &trackMaps, const QString &scenarioTitle);
    QString sensorSourceLabelForId(const QString &sensorId) const;

    QTimer m_timer;
    QElapsedTimer m_elapsed;

    SimulationClock *m_clock;
    RadarEngine *m_radar;
    OwnShipModel *m_ownShip;
    TrackModel *m_tracks;
    SensorModel *m_sensors;
    BearingModel *m_bearings;
    WeaponModel *m_weapons;
    SettingsManager *m_settings;
    ConfigurationManager *m_config;
    NetworkManager *m_network;
    ProtocolManager *m_protocols;

    int m_rangeExp;
    double m_maxRangeNM;
    bool m_showLabels;
    bool m_showVectors;
    bool m_showBearings;
    bool m_showRings;
    bool m_showGrid;
    bool m_northUp;
    QString m_centeredTrackId;
    bool m_ownShipSelected;
    QString m_activeScenarioName;
    bool m_scenarioActive;
    bool m_randomBehaviorEnabled;
    int m_nextTrackNumber;
    int m_simRevision;
};

#endif // SIMULATIONENGINE_H
