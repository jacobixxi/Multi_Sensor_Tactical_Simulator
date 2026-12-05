#include "SimulationEngine.h"
#include "CoordinateEngine.h"
#include "RadarEngine.h"
#include "SimulationClock.h"
#include "communications/NetworkManager.h"
#include "communications/ProtocolManager.h"
#include "configuration/ConfigurationManager.h"
#include "configuration/SettingsManager.h"
#include "models/BearingModel.h"
#include "models/OwnShipModel.h"
#include "models/SensorModel.h"
#include "models/TrackModel.h"
#include "models/WeaponModel.h"

#include <QDateTime>
#include <QRandomGenerator>
#include <QUuid>
#include <QtMath>
#include <cmath>

SimulationEngine::SimulationEngine(QObject *parent)
    : QObject(parent)
    , m_clock(new SimulationClock(this))
    , m_radar(new RadarEngine(this))
    , m_ownShip(new OwnShipModel(this))
    , m_tracks(new TrackModel(this))
    , m_sensors(new SensorModel(this))
    , m_bearings(new BearingModel(this))
    , m_weapons(new WeaponModel(this))
    , m_settings(new SettingsManager(this))
    , m_config(new ConfigurationManager(m_sensors, m_weapons, this))
    , m_network(new NetworkManager(this))
    , m_protocols(new ProtocolManager(m_network, m_tracks, m_ownShip, this))
    , m_rangeExp(m_settings->rangeExp())
    , m_maxRangeNM(std::pow(2.0, m_rangeExp))
    , m_showLabels(m_settings->showLabels())
    , m_showVectors(m_settings->showVectors())
    , m_showBearings(m_settings->showBearings())
    , m_showRings(m_settings->showRings())
    , m_showGrid(m_settings->showGrid())
    , m_northUp(m_settings->northUp())
    , m_ownShipSelected(false)
    , m_activeScenarioName(QStringLiteral("Littoral Surface & Air"))
    , m_scenarioActive(true)
    , m_randomBehaviorEnabled(false)
    , m_nextTrackNumber(8)
    , m_simRevision(0)
{
    connect(m_sensors, &SensorModel::sensorToggled, this, [this](const QString &, bool) {
        recomputeAllTrackGeometries(0.0);
        ++m_simRevision;
        emit frameUpdated();
    });
    connect(m_sensors, &SensorModel::sensorsChanged, this, [this]() {
        recomputeAllTrackGeometries(0.0);
        ++m_simRevision;
        emit frameUpdated();
    });
    connect(m_ownShip, &OwnShipModel::ownShipChanged, this, [this]() {
        recomputeAllTrackGeometries(0.0);
        m_bearings->recomputeIntersections(m_ownShip->latitude(), m_ownShip->longitude());
        ++m_simRevision;
        emit frameUpdated();
    });
    connect(m_protocols, &ProtocolManager::trackUpdatedFromProtocol, this, [this]() {
        recomputeAllTrackGeometries(0.0);
        ++m_simRevision;
        emit frameUpdated();
    });

    // Seed initial bearing lines matching the design
    m_bearings->addBearing(68.0, QStringLiteral("UNK"), QStringLiteral("#FFB95F"),
                           QStringLiteral("LOB 068°"), m_ownShip->latitude(), m_ownShip->longitude());
    m_bearings->addBearing(284.0, QStringLiteral("HST"), QStringLiteral("#FFB3AD"),
                           QStringLiteral("DF 284°"), m_ownShip->latitude(), m_ownShip->longitude());

    loadPresetScenario(QStringLiteral("littoral"));

    m_elapsed.start();
    connect(&m_timer, &QTimer::timeout, this, &SimulationEngine::onSimulationTick);
    m_timer.start(50); // 20 Hz simulation tick
}

SimulationClock *SimulationEngine::clock() const { return m_clock; }
RadarEngine *SimulationEngine::radar() const { return m_radar; }
OwnShipModel *SimulationEngine::ownShip() const { return m_ownShip; }
TrackModel *SimulationEngine::tracks() const { return m_tracks; }
SensorModel *SimulationEngine::sensors() const { return m_sensors; }
BearingModel *SimulationEngine::bearings() const { return m_bearings; }
WeaponModel *SimulationEngine::weapons() const { return m_weapons; }
SettingsManager *SimulationEngine::settings() const { return m_settings; }
ConfigurationManager *SimulationEngine::configuration() const { return m_config; }
NetworkManager *SimulationEngine::network() const { return m_network; }
ProtocolManager *SimulationEngine::protocols() const { return m_protocols; }

int SimulationEngine::rangeExp() const { return m_rangeExp; }
double SimulationEngine::maxRangeNM() const { return m_maxRangeNM; }

bool SimulationEngine::showLabels() const { return m_showLabels; }
void SimulationEngine::setShowLabels(bool v)
{
    if (m_showLabels == v) return;
    m_showLabels = v;
    m_settings->setShowLabels(v);
    emit scopeConfigChanged();
}

bool SimulationEngine::showVectors() const { return m_showVectors; }
void SimulationEngine::setShowVectors(bool v)
{
    if (m_showVectors == v) return;
    m_showVectors = v;
    m_settings->setShowVectors(v);
    emit scopeConfigChanged();
}

bool SimulationEngine::showBearings() const { return m_showBearings; }
void SimulationEngine::setShowBearings(bool v)
{
    if (m_showBearings == v) return;
    m_showBearings = v;
    m_settings->setShowBearings(v);
    emit scopeConfigChanged();
}

bool SimulationEngine::showRings() const { return m_showRings; }
void SimulationEngine::setShowRings(bool v)
{
    if (m_showRings == v) return;
    m_showRings = v;
    m_settings->setShowRings(v);
    emit scopeConfigChanged();
}

bool SimulationEngine::showGrid() const { return m_showGrid; }
void SimulationEngine::setShowGrid(bool v)
{
    if (m_showGrid == v) return;
    m_showGrid = v;
    m_settings->setShowGrid(v);
    emit scopeConfigChanged();
}

bool SimulationEngine::northUp() const { return m_northUp; }
void SimulationEngine::setNorthUp(bool v)
{
    if (m_northUp == v) return;
    m_northUp = v;
    m_settings->setNorthUp(v);
    emit scopeConfigChanged();
    ++m_simRevision;
    emit frameUpdated();
}

QString SimulationEngine::centeredTrackId() const { return m_centeredTrackId; }
bool SimulationEngine::ownShipSelected() const { return m_ownShipSelected; }
QString SimulationEngine::activeScenarioName() const { return m_activeScenarioName; }
bool SimulationEngine::scenarioActive() const { return m_scenarioActive; }
bool SimulationEngine::randomBehaviorEnabled() const { return m_randomBehaviorEnabled; }

void SimulationEngine::setRandomBehaviorEnabled(bool enabled)
{
    if (m_randomBehaviorEnabled == enabled)
        return;
    m_randomBehaviorEnabled = enabled;
    if (enabled) {
        for (TrackItem &t : m_tracks->mutableItems()) {
            if (t.behaviorMode == QLatin1String("MANUAL"))
                t.behaviorMode = QStringLiteral("AUTO");
            t.tacticTimer = 0.0; // trigger immediate decision on next tick
        }
    } else {
        for (TrackItem &t : m_tracks->mutableItems()) {
            if (t.behaviorMode == QLatin1String("AUTO")) {
                t.activeTactic = QStringLiteral("CRUISE");
                t.emconTimer = 0.0;
            }
        }
    }
    m_tracks->notifyAllUpdated();
    emit behaviorChanged();
    ++m_simRevision;
    emit frameUpdated();
}

QVariantMap SimulationEngine::behaviorSummary() const
{
    int atk = 0, esc = 0, anm = 0, pat = 0;
    for (const TrackItem &t : m_tracks->items()) {
        if (t.activeTactic == QLatin1String("INTERCEPT") || t.behaviorMode == QLatin1String("ATTACK"))
            ++atk;
        else if (t.activeTactic == QLatin1String("EVADE") || t.behaviorMode == QLatin1String("ESCAPE"))
            ++esc;
        else if (t.activeTactic == QLatin1String("ZIG-ZAG")
                 || t.activeTactic == QLatin1String("SURGE")
                 || t.activeTactic == QLatin1String("EMCON")
                 || t.behaviorMode == QLatin1String("ANOMALY"))
            ++anm;
        else
            ++pat;
    }
    QVariantMap m;
    m.insert(QStringLiteral("attack"), atk);
    m.insert(QStringLiteral("escape"), esc);
    m.insert(QStringLiteral("anomaly"), anm);
    m.insert(QStringLiteral("patrol"), pat);
    return m;
}

int SimulationEngine::simRevision() const { return m_simRevision; }

void SimulationEngine::setRangeByExp(int exp)
{
    const int clamped = qBound(-1, exp, 12);
    if (m_rangeExp == clamped)
        return;
    m_rangeExp = clamped;
    m_maxRangeNM = std::pow(2.0, m_rangeExp);
    m_settings->setRangeExp(m_rangeExp);
    emit scopeConfigChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::setRangeScale(double rangeNM)
{
    const double safe = qBound(0.5, rangeNM, 4096.0);
    setRangeByExp(qRound(std::log2(safe)));
}

void SimulationEngine::stepRange(int deltaExp)
{
    setRangeByExp(m_rangeExp + deltaExp);
}

void SimulationEngine::toggleSimRunning()
{
    m_clock->setRunning(!m_clock->isRunning());
}

void SimulationEngine::setSimSpeed(double speed)
{
    m_clock->setSpeedMultiplier(speed);
}

void SimulationEngine::startScenario()
{
    m_scenarioActive = true;
    m_clock->setRunning(true);
    emit scenarioChanged();
}

void SimulationEngine::stopScenario()
{
    m_scenarioActive = false;
    m_clock->setRunning(false);
    emit scenarioChanged();
}

void SimulationEngine::toggleBallTab(const QString &trackId)
{
    if (trackId.isEmpty())
        return;
    m_centeredTrackId = (m_centeredTrackId == trackId) ? QString() : trackId;
    emit scopeConfigChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::resetCenter()
{
    if (m_centeredTrackId.isEmpty())
        return;
    m_centeredTrackId.clear();
    emit scopeConfigChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::selectTrack(const QString &trackId)
{
    m_ownShipSelected = false;
    m_bearings->setSelectedBearingId(QString());
    m_tracks->setSelectedTrackId(trackId);
    emit selectionChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::selectBearing(const QString &lobId)
{
    if (lobId.isEmpty())
        return;
    m_ownShipSelected = false;
    m_tracks->setSelectedTrackId(QString());
    m_bearings->setSelectedBearingId(lobId);
    emit selectionChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::selectOwnShip()
{
    m_tracks->setSelectedTrackId(QString());
    m_bearings->setSelectedBearingId(QString());
    m_ownShipSelected = true;
    emit selectionChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::clearSelection()
{
    m_ownShipSelected = false;
    m_tracks->setSelectedTrackId(QString());
    m_bearings->setSelectedBearingId(QString());
    emit selectionChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::dropSelectedBearing()
{
    const QString id = m_bearings->selectedBearingId();
    if (id.isEmpty())
        return;
    m_bearings->removeBearingById(id);
    if (!m_tracks->items().isEmpty())
        m_tracks->setSelectedTrackId(m_tracks->items().first().trackId);
    ++m_simRevision;
    emit frameUpdated();
}

QVariantMap SimulationEngine::hitTestBearing(double dxPx, double dyPx, double scopeRadiusPx) const
{
    QVariantMap empty;
    if (!m_showBearings || !m_sensors->isSensorEnabled(QStringLiteral("BRG_SNR")))
        return empty;

    const double brgOffset = m_northUp ? 0.0 : -m_ownShip->course();
    const double hitTolPx = 10.0;
    double bestDist = hitTolPx + 1.0;
    QVariantMap best;

    auto testRay = [&](double origX, double origY, double bearingDeg, const QString &kind, const QString &id) {
        const double rad = qDegreesToRadians(bearingDeg + brgOffset - 90.0);
        const double dirX = std::cos(rad);
        const double dirY = std::sin(rad);
        const double vx = dxPx - origX;
        const double vy = dyPx - origY;
        const double proj = vx * dirX + vy * dirY;
        if (proj < 6.0 || proj > scopeRadiusPx + 6.0)
            return;
        const double perp = std::abs(vx * (-dirY) + vy * dirX);
        if (perp <= hitTolPx && perp < bestDist) {
            bestDist = perp;
            best.insert(QStringLiteral("kind"), kind);
            best.insert(QStringLiteral("id"), id);
        }
    };

    const QPointF ownOff = scopeCenterOffsetPx(scopeRadiusPx);

    // 1. Check Bearing Sensor (BRG_SNR) tracks
    for (const TrackItem &t : m_tracks->items()) {
        if (t.sensorId == QLatin1String("BRG_SNR") && t.sensorEnabled && t.status != QLatin1String("LOST")) {
            testRay(ownOff.x(), ownOff.y(), t.bearing, QStringLiteral("TRACK"), t.trackId);
        }
    }

    // 2. Check manual LOBs from BearingModel (always originate from Own Ship)
    for (const BearingLineItem &b : m_bearings->items()) {
        testRay(ownOff.x(), ownOff.y(), b.bearingDeg, QStringLiteral("LOB"), b.id);
    }

    return best;
}

void SimulationEngine::interrogateSelectedTrack()
{
    const QString id = m_tracks->selectedTrackId();
    if (!id.isEmpty()) {
        m_tracks->interrogateTrack(id);
        ++m_simRevision;
        emit frameUpdated();
    }
}

void SimulationEngine::setTrackBehavior(const QString &trackId, const QString &behaviorMode)
{
    TrackItem *t = m_tracks->findMutableById(trackId);
    if (!t)
        return;
    t->behaviorMode = behaviorMode.isEmpty() ? QStringLiteral("AUTO") : behaviorMode;
    t->tacticTimer = 0.0;
    t->emconTimer = 0.0;
    if (t->behaviorMode == QLatin1String("MANUAL")) {
        t->activeTactic = QStringLiteral("MANUAL");
        t->targetCourse = t->course;
        t->targetSpeed = t->baseSpeed;
    }
    m_tracks->notifyAllUpdated();
    emit behaviorChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::randomizeAllBehaviors()
{
    if (!m_randomBehaviorEnabled)
        m_randomBehaviorEnabled = true;

    for (TrackItem &t : m_tracks->mutableItems()) {
        t.behaviorMode = pickRandomStrategyForAllegiance(t.allegiance);
        t.tacticTimer = 0.0;
        t.emconTimer = 0.0;
    }
    recomputeAllTrackGeometries(0.1);
    emit behaviorChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::dropSelectedTrack()
{
    const QString id = m_tracks->selectedTrackId();
    if (id.isEmpty())
        return;
    if (m_centeredTrackId == id) {
        m_centeredTrackId.clear();
        emit scopeConfigChanged();
    }
    m_tracks->dropTrack(id);
    ++m_simRevision;
    emit frameUpdated();
}

QString SimulationEngine::injectTrack(const QString &category,
                                      const QString &allegiance,
                                      const QString &classification,
                                      const QString &sensorId,
                                      double bearingDeg,
                                      double rangeNM,
                                      double courseDeg,
                                      double speedKnots,
                                      double altitudeMeters,
                                      int quality)
{
    const QString cat = category.isEmpty() ? QStringLiteral("SRF") : category;
    const QString sId = sensorId.isEmpty()
        ? (cat == QLatin1String("AIR") ? QStringLiteral("AIR_RDR")
           : (cat == QLatin1String("SUB") ? QStringLiteral("HULL_SNR") : QStringLiteral("SURF_RDR")))
        : sensorId;

    TrackItem item;
    item.trackId = QStringLiteral("%1").arg(m_nextTrackNumber++, 4, 10, QLatin1Char('0'));
    item.uid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    item.category = cat;
    item.allegiance = allegiance.isEmpty() ? QStringLiteral("UNK") : allegiance;
    item.classification = classification.trimmed().isEmpty()
        ? (cat == QLatin1String("AIR") ? QStringLiteral("Injected Air")
           : (cat == QLatin1String("SUB") ? QStringLiteral("Injected Sub") : QStringLiteral("Injected Surface")))
        : classification.trimmed();
    item.bearing = CoordinateEngine::normalizeAngle360(bearingDeg);
    item.range = qMax(0.2, rangeNM);
    CoordinateEngine::bearingRangeToLatLon(m_ownShip->latitude(), m_ownShip->longitude(),
                                           item.bearing, item.range, &item.latitude, &item.longitude);

    double altM = altitudeMeters;
    if (qFuzzyIsNull(altM)) {
        if (cat == QLatin1String("AIR")) altM = 7000.0;
        else if (cat == QLatin1String("SUB")) altM = -160.0;
    }
    item.altitudeOrDepth = altM;
    item.altitudeDepthText = TrackModel::formatAltDepth(cat, altM);
    item.course = CoordinateEngine::normalizeAngle360(courseDeg);
    item.speed = qMax(0.0, speedKnots);
    item.quality = qBound(1, quality, 100);
    item.sensorId = sId;
    item.sensorSource = sensorSourceLabelForId(sId);
    item.status = QStringLiteral("TRACKING");
    item.sensorEnabled = m_sensors->isSensorEnabled(sId);
    item.behaviorMode = m_randomBehaviorEnabled ? QStringLiteral("AUTO") : QStringLiteral("MANUAL");
    item.activeTactic = QStringLiteral("CRUISE");
    item.baseSpeed = item.speed;
    item.targetCourse = item.course;
    item.targetSpeed = item.speed;
    item.tacticTimer = 0.0;
    item.emconTimer = 0.0;
    item.ageSeconds = 0.0;
    item.trailTimer = 0.0;
    item.detectedTime = m_clock->utcString();
    item.lastUpdateTime = item.detectedTime;
    item.trail.append({item.latitude, item.longitude});

    const QString createdId = m_tracks->addTrack(item);
    recomputeAllTrackGeometries(0.0);
    ++m_simRevision;
    emit frameUpdated();
    return createdId;
}

QString SimulationEngine::applyOwnShipEdit(const QString &name,
                                           const QString &latStr,
                                           const QString &lonStr,
                                           double courseDeg,
                                           double speedKnots,
                                           double headingDeg,
                                           const QString &depthStr,
                                           const QString &utcStr)
{
    const QString err = m_ownShip->validateAndApply(name, latStr, lonStr, courseDeg, speedKnots, headingDeg, depthStr);
    if (!err.isEmpty())
        return err;

    if (!utcStr.trimmed().isEmpty() && !m_clock->setUtcFromString(utcStr))
        return QStringLiteral("Invalid UTC time. Use HH:MM:SSZ format (e.g. 12:15:40Z).");

    return QString();
}

void SimulationEngine::plotBearing(double bearingDeg,
                                   const QString &allegiance,
                                   const QString &colorHex,
                                   const QString &label)
{
    m_bearings->addBearing(bearingDeg, allegiance, colorHex, label,
                           m_ownShip->latitude(), m_ownShip->longitude());
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::removeBearing(int index)
{
    m_bearings->removeBearing(index);
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::clearBearings()
{
    m_bearings->clearBearings();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::loadPresetScenario(const QString &presetKey)
{
    QString fileKey = QStringLiteral("littoral_surface_air.json");
    if (presetKey == QLatin1String("asw"))
        fileKey = QStringLiteral("asw_subsurface_ambush.json");
    else if (presetKey == QLatin1String("strait"))
        fileKey = QStringLiteral("strait_intercept_alpha.json");

    if (loadSavedScenario(fileKey))
        return;

    // Fallback built-in preset if disk scenarios are missing
    QVariantList list;
    auto mk = [](const QString &id, const QString &all, const QString &cat, const QString &cls,
                 double brg, double rng, double crs, double spd, double altM,
                 const QString &sId, const QString &src, int qual) {
        QVariantMap m;
        m.insert(QStringLiteral("trackId"), id);
        m.insert(QStringLiteral("allegiance"), all);
        m.insert(QStringLiteral("category"), cat);
        m.insert(QStringLiteral("classification"), cls);
        m.insert(QStringLiteral("bearing"), brg);
        m.insert(QStringLiteral("range"), rng);
        m.insert(QStringLiteral("course"), crs);
        m.insert(QStringLiteral("speed"), spd);
        m.insert(QStringLiteral("altitudeMeters"), altM);
        m.insert(QStringLiteral("sensorId"), sId);
        m.insert(QStringLiteral("sensorSource"), src);
        m.insert(QStringLiteral("quality"), qual);
        return m;
    };

    if (presetKey == QLatin1String("asw")) {
        list << mk(QStringLiteral("0001"), QStringLiteral("HST"), QStringLiteral("SUB"), QStringLiteral("SSN Contact"), 35, 18.2, 215, 14, -240, QStringLiteral("HULL_SNR"), QStringLiteral("HULL SONAR"), 81)
             << mk(QStringLiteral("0002"), QStringLiteral("HST"), QStringLiteral("SUB"), QStringLiteral("UUV Autonomous"), 292, 14.6, 112, 6, -120, QStringLiteral("TOWED_SNR"), QStringLiteral("TOWED SONAR"), 72)
             << mk(QStringLiteral("0003"), QStringLiteral("FRD"), QStringLiteral("AIR"), QStringLiteral("ASW Helo MH-60R"), 40, 21.0, 40, 110, 450, QStringLiteral("AIR_RDR"), QStringLiteral("AIR RDR + IFF"), 97)
             << mk(QStringLiteral("0004"), QStringLiteral("NEU"), QStringLiteral("SRF"), QStringLiteral("Fishing Trawler"), 162, 44.0, 340, 7, 0, QStringLiteral("SURF_RDR"), QStringLiteral("SURF RDR"), 88)
             << mk(QStringLiteral("0005"), QStringLiteral("HST"), QStringLiteral("AIR"), QStringLiteral("MPA Shadow"), 310, 78.0, 140, 280, 5500, QStringLiteral("ESM"), QStringLiteral("ESM + AIR RDR"), 85);
        loadTrackMaps(list, QStringLiteral("ASW Subsurface Ambush"));
    } else {
        list << mk(QStringLiteral("0001"), QStringLiteral("HST"), QStringLiteral("SRF"), QStringLiteral("Frigate (FFG)"), 143, 48.7, 215, 18, 0, QStringLiteral("SURF_RDR"), QStringLiteral("SURF RDR + ESM"), 94)
             << mk(QStringLiteral("0002"), QStringLiteral("HST"), QStringLiteral("AIR"), QStringLiteral("Strike Fighter"), 316, 62.1, 136, 420, 7315, QStringLiteral("AIR_RDR"), QStringLiteral("AIR RDR"), 89)
             << mk(QStringLiteral("0003"), QStringLiteral("FRD"), QStringLiteral("AIR"), QStringLiteral("MPRA P-8A"), 52, 34.0, 85, 310, 6400, QStringLiteral("AIR_RDR"), QStringLiteral("AIR RDR + IFF"), 98)
             << mk(QStringLiteral("0004"), QStringLiteral("UNK"), QStringLiteral("SRF"), QStringLiteral("Merchant Tanker"), 245, 58.4, 190, 12, 0, QStringLiteral("SURF_RDR"), QStringLiteral("SURF RDR"), 82)
             << mk(QStringLiteral("0005"), QStringLiteral("HST"), QStringLiteral("SUB"), QStringLiteral("SSK Diesel-Elec"), 28, 22.5, 210, 8, -180, QStringLiteral("HULL_SNR"), QStringLiteral("HULL SONAR"), 76)
             << mk(QStringLiteral("0006"), QStringLiteral("FRD"), QStringLiteral("SRF"), QStringLiteral("Destroyer (DDG)"), 198, 29.0, 42, 19, 0, QStringLiteral("LINK16"), QStringLiteral("SURF RDR + LINK"), 99)
             << mk(QStringLiteral("0007"), QStringLiteral("NEU"), QStringLiteral("SRF"), QStringLiteral("Container Ship"), 218, 54.0, 95, 14, 0, QStringLiteral("SURF_RDR"), QStringLiteral("SURF RDR + AIS"), 96);
        loadTrackMaps(list, QStringLiteral("Littoral Surface & Air"));
    }
}

bool SimulationEngine::loadSavedScenario(const QString &nameOrFile)
{
    const QVariantMap scn = m_config->loadScenarioJson(nameOrFile);
    if (scn.isEmpty())
        return false;
    const QVariantList trks = scn.value(QStringLiteral("tracks")).toList();
    if (trks.isEmpty())
        return false;
    loadTrackMaps(trks, scn.value(QStringLiteral("name")).toString());
    return true;
}

QString SimulationEngine::saveScenario(const QString &name,
                                       const QString &description,
                                       const QVariantList &draftTracks,
                                       bool loadToPpi)
{
    QString err;
    if (!m_config->saveScenarioJson(name, description, draftTracks, &err))
        return err;

    if (loadToPpi)
        loadTrackMaps(draftTracks, name.trimmed());

    return QString();
}

bool SimulationEngine::deleteSavedScenario(const QString &nameOrFile)
{
    return m_config->deleteScenarioJson(nameOrFile);
}

QVariantList SimulationEngine::exportActiveTracksForBuilder() const
{
    QVariantList out;
    for (const TrackItem &t : m_tracks->items()) {
        QVariantMap m;
        m.insert(QStringLiteral("trackId"), t.trackId);
        m.insert(QStringLiteral("allegiance"), t.allegiance);
        m.insert(QStringLiteral("category"), t.category);
        m.insert(QStringLiteral("classification"), t.classification);
        m.insert(QStringLiteral("sensorId"), t.sensorId);
        m.insert(QStringLiteral("sensorSource"), t.sensorSource);
        m.insert(QStringLiteral("bearing"), t.bearing);
        m.insert(QStringLiteral("range"), t.range);
        m.insert(QStringLiteral("course"), t.course);
        m.insert(QStringLiteral("speed"), t.speed);
        m.insert(QStringLiteral("altitudeMeters"), t.altitudeOrDepth);
        m.insert(QStringLiteral("quality"), t.quality);
        m.insert(QStringLiteral("behaviorMode"), t.behaviorMode);
        out.append(m);
    }
    return out;
}

void SimulationEngine::loadTrackMaps(const QVariantList &trackMaps, const QString &scenarioTitle)
{
    QVector<TrackItem> parsed;
    int maxIdNum = 0;

    for (const QVariant &v : trackMaps) {
        const QVariantMap m = v.toMap();
        TrackItem t;
        t.trackId = m.value(QStringLiteral("trackId"), QStringLiteral("0001")).toString();
        bool okId = false;
        const int num = t.trackId.toInt(&okId);
        if (okId) maxIdNum = qMax(maxIdNum, num);

        t.uid = QUuid::createUuid().toString(QUuid::WithoutBraces);
        t.category = m.value(QStringLiteral("category"), QStringLiteral("SRF")).toString();
        t.allegiance = m.value(QStringLiteral("allegiance"), QStringLiteral("UNK")).toString();
        t.classification = m.value(QStringLiteral("classification"), QStringLiteral("Unknown Contact")).toString();
        t.bearing = CoordinateEngine::normalizeAngle360(m.value(QStringLiteral("bearing"), 0.0).toDouble());
        t.range = qMax(0.2, m.value(QStringLiteral("range"), 20.0).toDouble());

        if (m.contains(QStringLiteral("latitude")) && m.contains(QStringLiteral("longitude"))) {
            t.latitude = m.value(QStringLiteral("latitude")).toDouble();
            t.longitude = m.value(QStringLiteral("longitude")).toDouble();
        } else {
            CoordinateEngine::bearingRangeToLatLon(m_ownShip->latitude(), m_ownShip->longitude(),
                                                   t.bearing, t.range, &t.latitude, &t.longitude);
        }

        double altM = m.value(QStringLiteral("altitudeMeters"), 0.0).toDouble();
        if (!m.contains(QStringLiteral("altitudeMeters"))) {
            if (t.category == QLatin1String("AIR")) altM = 7315.0;
            else if (t.category == QLatin1String("SUB")) altM = -180.0;
        }
        t.altitudeOrDepth = altM;
        t.altitudeDepthText = TrackModel::formatAltDepth(t.category, altM);
        t.course = CoordinateEngine::normalizeAngle360(m.value(QStringLiteral("course"), 0.0).toDouble());
        t.speed = qMax(0.0, m.value(QStringLiteral("speed"), 0.0).toDouble());
        t.quality = qBound(1, m.value(QStringLiteral("quality"), 90).toInt(), 100);
        t.sensorId = m.value(QStringLiteral("sensorId"), QStringLiteral("SURF_RDR")).toString();
        t.sensorSource = m.value(QStringLiteral("sensorSource"), sensorSourceLabelForId(t.sensorId)).toString();
        t.status = QStringLiteral("TRACKING");
        t.sensorEnabled = m_sensors->isSensorEnabled(t.sensorId);
        t.behaviorMode = m.value(QStringLiteral("behaviorMode"),
                                 m_randomBehaviorEnabled ? QStringLiteral("AUTO") : QStringLiteral("MANUAL")).toString();
        t.activeTactic = QStringLiteral("CRUISE");
        t.baseSpeed = t.speed;
        t.targetCourse = t.course;
        t.targetSpeed = t.speed;
        t.tacticTimer = 0.0;
        t.emconTimer = 0.0;
        t.ageSeconds = 0.0;
        t.trailTimer = 0.0;
        t.detectedTime = m_clock->utcString();
        t.lastUpdateTime = t.detectedTime;
        t.trail.append({t.latitude, t.longitude});
        parsed.append(t);
    }

    m_nextTrackNumber = qMax(m_nextTrackNumber, maxIdNum + 1);
    m_centeredTrackId.clear();
    m_tracks->replaceAllTracks(parsed);
    recomputeAllTrackGeometries(0.0);

    m_activeScenarioName = scenarioTitle;
    m_scenarioActive = true;
    emit scopeConfigChanged();
    emit scenarioChanged();
    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::onSimulationTick()
{
    const qint64 elapsedMs = m_elapsed.restart();
    const double realDt = qBound(0.005, elapsedMs / 1000.0, 0.25);

    if (!m_clock->isRunning())
        return;

    const double simDt = m_clock->advance(realDt);
    if (simDt <= 0.0)
        return;

    m_ownShip->advancePosition(simDt);
    recomputeAllTrackGeometries(simDt);

    const QVariantMap sel = m_tracks->selectedTrack();
    const double selRng = sel.isEmpty() ? 48.7 : sel.value(QStringLiteral("range")).toDouble();
    m_radar->step(simDt, m_tracks->visibleCount(), selRng);

    ++m_simRevision;
    emit frameUpdated();
}

void SimulationEngine::recomputeAllTrackGeometries(double simDtSeconds)
{
    QVector<TrackItem> &items = m_tracks->mutableItems();
    const double ownLat = m_ownShip->latitude();
    const double ownLon = m_ownShip->longitude();
    const double ownCrs = m_ownShip->course();
    const double ownSpd = m_ownShip->speed();

    for (int i = 0; i < items.size(); ++i) {
        TrackItem &t = items[i];

        if (simDtSeconds > 0.0) {
            updateTrackBehaviorAI(t, ownLat, ownLon, simDtSeconds);

            CoordinateEngine::advanceLatLon(t.latitude, t.longitude,
                                            t.course, t.speed, simDtSeconds,
                                            &t.latitude, &t.longitude);
            t.trailTimer += simDtSeconds;
            if (t.trailTimer >= 2.5) {
                t.trailTimer = 0.0;
                t.trail.append({t.latitude, t.longitude});
                while (t.trail.size() > 18)
                    t.trail.removeFirst();
            }
        }

        CoordinateEngine::latLonToBearingRange(ownLat, ownLon,
                                               t.latitude, t.longitude,
                                               &t.bearing, &t.range);

        bool validTcpa = false;
        CoordinateEngine::computeCpaTcpa(ownLat, ownLon, ownCrs, ownSpd,
                                         t.latitude, t.longitude, t.course, t.speed,
                                         &t.cpaNM, &t.tcpaMin, &validTcpa);
        t.validTcpa = validTcpa;
        t.cpaText = QStringLiteral("%1 NM").arg(t.cpaNM, 0, 'f', 1);
        t.tcpaText = validTcpa ? QStringLiteral("%1m").arg(qRound(t.tcpaMin)) : QStringLiteral("--");

        // Sensor detection, ageing, loss & reacquisition
        t.sensorEnabled = m_sensors->isSensorEnabled(t.sensorId);
        const double maxSensorRng = m_sensors->sensorMaxRange(t.sensorId);
        const bool isAcoustic = m_sensors->isSensorAcoustic(t.sensorId);
        const int detQuality = m_radar->evaluateDetectionQuality(t.range, maxSensorRng, isAcoustic, t.sensorEnabled);

        if (t.emconTimer > 0.0) {
            t.quality = qMax(10, detQuality / 3);
            t.ageSeconds += simDtSeconds;
            t.status = QStringLiteral("COASTING");
        } else if (detQuality > 0) {
            t.quality = detQuality;
            t.ageSeconds = 0.0;
            t.status = QStringLiteral("TRACKING");
            t.lastUpdateTime = m_clock->utcString();
        } else {
            if (simDtSeconds > 0.0)
                t.ageSeconds += simDtSeconds;
            if (!t.sensorEnabled) {
                t.status = QStringLiteral("OFFLINE");
            } else if (t.ageSeconds > 18.0) {
                t.status = QStringLiteral("LOST");
            } else {
                t.status = QStringLiteral("COASTING");
            }
        }
    }

    m_tracks->notifyAllUpdated();
    emit behaviorChanged();
}

QString SimulationEngine::pickRandomStrategyForAllegiance(const QString &allegiance) const
{
    const int roll = QRandomGenerator::global()->bounded(100);
    if (allegiance == QLatin1String("HST")) {
        if (roll < 48) return QStringLiteral("ATTACK");
        if (roll < 78) return QStringLiteral("ANOMALY");
        return QStringLiteral("ESCAPE");
    }
    if (allegiance == QLatin1String("UNK")) {
        if (roll < 35) return QStringLiteral("ANOMALY");
        if (roll < 65) return QStringLiteral("PATROL");
        if (roll < 85) return QStringLiteral("ESCAPE");
        return QStringLiteral("ATTACK");
    }
    if (allegiance == QLatin1String("NEU")) {
        if (roll < 65) return QStringLiteral("PATROL");
        if (roll < 90) return QStringLiteral("ESCAPE");
        return QStringLiteral("ANOMALY");
    }
    // FRD
    return (roll < 75) ? QStringLiteral("PATROL") : QStringLiteral("ATTACK");
}

void SimulationEngine::updateTrackBehaviorAI(TrackItem &t, double ownLat, double ownLon, double simDtSeconds)
{
    if (t.emconTimer > 0.0)
        t.emconTimer = qMax(0.0, t.emconTimer - simDtSeconds);

    const bool aiActive = (t.behaviorMode != QLatin1String("MANUAL"))
                          && (m_randomBehaviorEnabled || t.behaviorMode != QLatin1String("AUTO"));
    if (!aiActive) {
        if (t.behaviorMode == QLatin1String("MANUAL"))
            t.activeTactic = QStringLiteral("MANUAL");
        else
            t.activeTactic = QStringLiteral("CRUISE");
        return;
    }

    auto *rng = QRandomGenerator::global();
    double brgToOwn = 0.0, distToOwn = 0.0;
    CoordinateEngine::latLonToBearingRange(t.latitude, t.longitude, ownLat, ownLon, &brgToOwn, &distToOwn);

    QString mode = t.behaviorMode;
    t.tacticTimer -= simDtSeconds;

    if (mode == QLatin1String("AUTO")) {
        if (t.tacticTimer <= 0.0) {
            mode = pickRandomStrategyForAllegiance(t.allegiance);
            // Store chosen dynamic tactic while keeping mode AUTO so it re-evaluates next cycle
            if (mode == QLatin1String("ATTACK")) t.activeTactic = QStringLiteral("INTERCEPT");
            else if (mode == QLatin1String("ESCAPE")) t.activeTactic = QStringLiteral("EVADE");
            else if (mode == QLatin1String("ANOMALY")) {
                const int aRoll = rng->bounded(3);
                t.activeTactic = (aRoll == 0) ? QStringLiteral("ZIG-ZAG")
                               : ((aRoll == 1) ? QStringLiteral("SURGE") : QStringLiteral("EMCON"));
                if (t.activeTactic == QLatin1String("EMCON"))
                    t.emconTimer = 4.0 + rng->bounded(4);
            } else {
                t.activeTactic = QStringLiteral("PATROL");
            }
            t.tacticTimer = 14.0 + rng->bounded(18);
        }
        // Infer current mode from activeTactic during AUTO window
        if (t.activeTactic == QLatin1String("INTERCEPT")) mode = QStringLiteral("ATTACK");
        else if (t.activeTactic == QLatin1String("EVADE")) mode = QStringLiteral("ESCAPE");
        else if (t.activeTactic == QLatin1String("ZIG-ZAG")
                 || t.activeTactic == QLatin1String("SURGE")
                 || t.activeTactic == QLatin1String("EMCON")) mode = QStringLiteral("ANOMALY");
        else mode = QStringLiteral("PATROL");
    }

    const double base = qMax(4.0, t.baseSpeed);
    const double maxCatSpd = (t.category == QLatin1String("AIR")) ? 650.0
                           : ((t.category == QLatin1String("SUB")) ? 28.0 : 38.0);

    if (mode == QLatin1String("ATTACK")) {
        t.activeTactic = QStringLiteral("INTERCEPT");
        if (distToOwn < 3.5) {
            // Break-away weave after close pass
            t.targetCourse = CoordinateEngine::normalizeAngle360(brgToOwn + 125.0);
        } else {
            // Lead pursuit toward Own Ship
            const double leadBias = (t.category == QLatin1String("AIR")) ? 8.0 : 15.0;
            const double jitter = (t.tacticTimer <= 0.0) ? (rng->bounded(17) - 8) : 0.0;
            t.targetCourse = CoordinateEngine::normalizeAngle360(brgToOwn + leadBias * 0.25 + jitter);
        }
        t.targetSpeed = qMin(maxCatSpd, base * 1.22);
        if (t.tacticTimer <= 0.0 && t.behaviorMode == QLatin1String("ATTACK"))
            t.tacticTimer = 10.0 + rng->bounded(10);
    } else if (mode == QLatin1String("ESCAPE")) {
        t.activeTactic = QStringLiteral("EVADE");
        if (t.tacticTimer <= 0.0) {
            const double evadeOffset = rng->bounded(71) - 35; // +-35 deg jink away
            t.targetCourse = CoordinateEngine::normalizeAngle360(brgToOwn + 180.0 + evadeOffset);
            t.tacticTimer = 12.0 + rng->bounded(12);
        } else {
            // Continuously steer generally away from Own Ship
            const double diff = std::fmod((t.targetCourse - (brgToOwn + 180.0) + 540.0), 360.0) - 180.0;
            if (std::abs(diff) > 65.0)
                t.targetCourse = CoordinateEngine::normalizeAngle360(brgToOwn + 180.0);
        }
        t.targetSpeed = qMin(maxCatSpd, (distToOwn < 40.0) ? base * 1.32 : base * 1.10);
    } else if (mode == QLatin1String("ANOMALY")) {
        if (t.tacticTimer <= 0.0) {
            const int kind = rng->bounded(3);
            if (kind == 0) {
                t.activeTactic = QStringLiteral("ZIG-ZAG");
                const double turn = (rng->bounded(2) == 0 ? 1.0 : -1.0) * (65.0 + rng->bounded(85));
                t.targetCourse = CoordinateEngine::normalizeAngle360(t.course + turn);
                t.targetSpeed = qBound(3.0, base * (0.85 + rng->bounded(45) / 100.0), maxCatSpd);
            } else if (kind == 1) {
                t.activeTactic = QStringLiteral("SURGE");
                t.targetCourse = CoordinateEngine::normalizeAngle360(brgToOwn + (rng->bounded(80) - 40));
                t.targetSpeed = qMin(maxCatSpd, base * 1.45);
            } else {
                t.activeTactic = QStringLiteral("EMCON");
                t.emconTimer = 4.0 + rng->bounded(4);
                t.targetCourse = CoordinateEngine::normalizeAngle360(t.course + (rng->bounded(120) - 60));
                t.targetSpeed = qMax(2.0, base * 0.55);
            }
            t.tacticTimer = 6.0 + rng->bounded(9);
        }
    } else {
        // PATROL
        t.activeTactic = QStringLiteral("PATROL");
        if (t.tacticTimer <= 0.0) {
            t.targetCourse = CoordinateEngine::normalizeAngle360(t.course + (rng->bounded(41) - 20));
            t.targetSpeed = base;
            t.tacticTimer = 18.0 + rng->bounded(18);
        }
    }

    // Smooth turn rate & acceleration toward targetCourse / targetSpeed
    const double turnRateDegPerSec = (t.category == QLatin1String("AIR")) ? 10.0
                                   : ((t.category == QLatin1String("SUB")) ? 3.5 : 2.5);
    const double maxTurn = turnRateDegPerSec * simDtSeconds;
    double deltaCrs = std::fmod((t.targetCourse - t.course + 540.0), 360.0) - 180.0;
    if (std::abs(deltaCrs) <= maxTurn)
        t.course = t.targetCourse;
    else
        t.course = CoordinateEngine::normalizeAngle360(t.course + (deltaCrs > 0.0 ? maxTurn : -maxTurn));

    const double accelRate = (t.category == QLatin1String("AIR")) ? 28.0 : 2.5;
    const double maxSpdDelta = accelRate * simDtSeconds;
    const double deltaSpd = t.targetSpeed - t.speed;
    if (std::abs(deltaSpd) <= maxSpdDelta)
        t.speed = t.targetSpeed;
    else
        t.speed += (deltaSpd > 0.0 ? maxSpdDelta : -maxSpdDelta);
}

QPointF SimulationEngine::scopeCenterOffsetPx(double scopeRadiusPx) const
{
    if (m_centeredTrackId.isEmpty())
        return QPointF(0.0, 0.0);

    const TrackItem *ct = m_tracks->findById(m_centeredTrackId);
    if (!ct)
        return QPointF(0.0, 0.0);

    const QPointF p = CoordinateEngine::bearingRangeToScreen(
        ct->bearing, ct->range, m_maxRangeNM, scopeRadiusPx, m_northUp, m_ownShip->course());
    return QPointF(-p.x(), -p.y());
}

QPointF SimulationEngine::projectTrackPositionPx(int trackIndex, double scopeRadiusPx) const
{
    const QVector<TrackItem> &items = m_tracks->items();
    if (trackIndex < 0 || trackIndex >= items.size())
        return QPointF(0.0, 0.0);

    const TrackItem &t = items.at(trackIndex);
    const QPointF rel = CoordinateEngine::bearingRangeToScreen(
        t.bearing, t.range, m_maxRangeNM, scopeRadiusPx, m_northUp, m_ownShip->course());
    const QPointF off = scopeCenterOffsetPx(scopeRadiusPx);
    return rel + off;
}

QVariantList SimulationEngine::projectTrackTrailPx(int trackIndex, double scopeRadiusPx) const
{
    QVariantList out;
    const QVector<TrackItem> &items = m_tracks->items();
    if (trackIndex < 0 || trackIndex >= items.size())
        return out;

    const TrackItem &t = items.at(trackIndex);
    const QPointF off = scopeCenterOffsetPx(scopeRadiusPx);

    for (const TrackTrailPoint &pt : t.trail) {
        double brg = 0.0;
        double rng = 0.0;
        CoordinateEngine::latLonToBearingRange(m_ownShip->latitude(), m_ownShip->longitude(),
                                               pt.latitude, pt.longitude, &brg, &rng);
        const QPointF p = CoordinateEngine::bearingRangeToScreen(
            brg, rng, m_maxRangeNM, scopeRadiusPx, m_northUp, m_ownShip->course()) + off;
        QVariantMap m;
        m.insert(QStringLiteral("x"), p.x());
        m.insert(QStringLiteral("y"), p.y());
        out.append(m);
    }
    return out;
}

QPointF SimulationEngine::projectLatLonPx(double latDeg, double lonDeg, double scopeRadiusPx) const
{
    double brg = 0.0;
    double rng = 0.0;
    CoordinateEngine::latLonToBearingRange(m_ownShip->latitude(), m_ownShip->longitude(),
                                           latDeg, lonDeg, &brg, &rng);
    const QPointF p = CoordinateEngine::bearingRangeToScreen(
        brg, rng, m_maxRangeNM, scopeRadiusPx, m_northUp, m_ownShip->course());
    return p + scopeCenterOffsetPx(scopeRadiusPx);
}

QString SimulationEngine::formatCursorBearingRange(double dxPx, double dyPx, double scopeRadiusPx) const
{
    // Always keep cursor readout relative to Own Ship even when Ball Tab is active
    const QPointF off = scopeCenterOffsetPx(scopeRadiusPx);
    const double relX = dxPx - off.x();
    const double relY = dyPx - off.y();

    double brgDeg = 0.0;
    double rngNM = 0.0;
    CoordinateEngine::screenToBearingRange(relX, relY, m_maxRangeNM, scopeRadiusPx,
                                            m_northUp, m_ownShip->course(), &brgDeg, &rngNM);

    const int brgInt = qRound(brgDeg) % 360;
    const QString rngStr = (m_maxRangeNM < 4.0)
        ? QString::number(rngNM, 'f', 2)
        : QString::number(rngNM, 'f', 1);

    return QStringLiteral("%1° / %2 NM")
        .arg(brgInt, 3, 10, QLatin1Char('0'))
        .arg(rngStr);
}

double SimulationEngine::targetScaleFactor() const
{
    return qBound(0.62, 1.0 + (6 - m_rangeExp) * 0.075, 1.55);
}

QString SimulationEngine::sensorSourceLabelForId(const QString &sensorId) const
{
    if (sensorId == QLatin1String("AIR_RDR")) return QStringLiteral("AIR RDR");
    if (sensorId == QLatin1String("SURF_RDR")) return QStringLiteral("SURF RDR");
    if (sensorId == QLatin1String("HULL_SNR")) return QStringLiteral("HULL SONAR");
    if (sensorId == QLatin1String("TOWED_SNR")) return QStringLiteral("TOWED SONAR");
    if (sensorId == QLatin1String("ESM")) return QStringLiteral("ESM");
    if (sensorId == QLatin1String("LINK16")) return QStringLiteral("LINK 16");
    if (sensorId == QLatin1String("BRG_SNR")) return QStringLiteral("BEARING DF");
    return sensorId;
}
