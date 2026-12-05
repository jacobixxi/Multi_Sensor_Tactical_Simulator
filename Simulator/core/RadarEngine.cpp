#include "RadarEngine.h"
#include "CoordinateEngine.h"

#include <QtMath>
#include <cmath>

RadarEngine::RadarEngine(QObject *parent)
    : QObject(parent)
    , m_sweepAngle(48.0)
    , m_prevSweepAngle(48.0)
    , m_sweepRpm(24.0)
    , m_radarGain(76)
    , m_seaClutter(32)
    , m_sonarSensitivity(84)
    , m_prfHz(1250)
    , m_pulseWidthUs(1.4)
    , m_soundSpeedMs(1502)
    , m_ductLayer(QStringLiteral("SURFACE"))
    , m_signalStrengthDbm(-67.2)
    , m_snrDb(24.8)
    , m_noiseFloorDbm(-92.0)
    , m_clutterLevelPct(32)
    , m_detectionQualityPct(91)
    , m_phaseSec(0.0)
{
    rebuildWaveforms(0.0, 7, 48.7);
}

double RadarEngine::sweepAngle() const { return m_sweepAngle; }

double RadarEngine::sweepRpm() const { return m_sweepRpm; }
void RadarEngine::setSweepRpm(double rpm)
{
    const double clamped = qBound(6.0, rpm, 48.0);
    if (qFuzzyCompare(m_sweepRpm, clamped))
        return;
    m_sweepRpm = clamped;
    emit parametersChanged();
}

int RadarEngine::radarGain() const { return m_radarGain; }
void RadarEngine::setRadarGain(int gain)
{
    const int clamped = qBound(0, gain, 100);
    if (m_radarGain == clamped)
        return;
    m_radarGain = clamped;
    emit parametersChanged();
    rebuildWaveforms(m_phaseSec, 7, 48.7);
    emit diagnosticsUpdated();
}

int RadarEngine::seaClutter() const { return m_seaClutter; }
void RadarEngine::setSeaClutter(int clutter)
{
    const int clamped = qBound(0, clutter, 100);
    if (m_seaClutter == clamped)
        return;
    m_seaClutter = clamped;
    emit parametersChanged();
    rebuildWaveforms(m_phaseSec, 7, 48.7);
    emit diagnosticsUpdated();
}

int RadarEngine::sonarSensitivity() const { return m_sonarSensitivity; }
void RadarEngine::setSonarSensitivity(int sens)
{
    const int clamped = qBound(0, sens, 100);
    if (m_sonarSensitivity == clamped)
        return;
    m_sonarSensitivity = clamped;
    emit parametersChanged();
    rebuildWaveforms(m_phaseSec, 7, 48.7);
    emit diagnosticsUpdated();
}

int RadarEngine::prfHz() const { return m_prfHz; }
void RadarEngine::setPrfHz(int prf)
{
    const int clamped = qBound(100, prf, 10000);
    if (m_prfHz == clamped)
        return;
    m_prfHz = clamped;
    emit parametersChanged();
}

double RadarEngine::pulseWidthUs() const { return m_pulseWidthUs; }
void RadarEngine::setPulseWidthUs(double us)
{
    const double clamped = qBound(0.1, us, 25.0);
    if (qFuzzyCompare(m_pulseWidthUs, clamped))
        return;
    m_pulseWidthUs = clamped;
    emit parametersChanged();
}

int RadarEngine::soundSpeedMs() const { return m_soundSpeedMs; }
void RadarEngine::setSoundSpeedMs(int svp)
{
    const int clamped = qBound(1450, svp, 1560);
    if (m_soundSpeedMs == clamped)
        return;
    m_soundSpeedMs = clamped;
    emit parametersChanged();
}

QString RadarEngine::ductLayer() const { return m_ductLayer; }
void RadarEngine::setDuctLayer(const QString &layer)
{
    if (m_ductLayer == layer)
        return;
    m_ductLayer = layer;
    emit parametersChanged();
}

double RadarEngine::signalStrengthDbm() const { return m_signalStrengthDbm; }
double RadarEngine::snrDb() const { return m_snrDb; }
double RadarEngine::noiseFloorDbm() const { return m_noiseFloorDbm; }
int RadarEngine::clutterLevelPct() const { return m_clutterLevelPct; }
int RadarEngine::detectionQualityPct() const { return m_detectionQualityPct; }

QString RadarEngine::seaStateLabel() const
{
    if (m_seaClutter < 25) return QStringLiteral("SS-2 (Calm)");
    if (m_seaClutter < 50) return QStringLiteral("SS-3 (Mod)");
    if (m_seaClutter < 75) return QStringLiteral("SS-4 (Rough)");
    return QStringLiteral("SS-5 (Heavy)");
}

QVariantList RadarEngine::aScopeSamples() const { return m_aScopeSamples; }
QVariantList RadarEngine::sonarSpectrumSamples() const { return m_sonarSpectrumSamples; }

bool RadarEngine::step(double simDtSeconds, int activeTargetCount, double selectedTargetRangeNM)
{
    if (simDtSeconds <= 0.0)
        return false;

    m_phaseSec += simDtSeconds;
    m_prevSweepAngle = m_sweepAngle;
    const double degPerSec = (m_sweepRpm / 60.0) * 360.0;
    m_sweepAngle = CoordinateEngine::normalizeAngle360(m_sweepAngle + degPerSec * simDtSeconds);

    rebuildWaveforms(m_phaseSec, activeTargetCount, selectedTargetRangeNM);
    emit sweepUpdated();
    emit diagnosticsUpdated();

    return m_sweepAngle < m_prevSweepAngle;
}

int RadarEngine::evaluateDetectionQuality(double rangeNM, double maxSensorRangeNM, bool isAcoustic, bool sensorEnabled) const
{
    if (!sensorEnabled || maxSensorRangeNM <= 0.0)
        return 0;
    if (rangeNM > maxSensorRangeNM)
        return 0;

    const double ratio = qBound(0.0, rangeNM / maxSensorRangeNM, 1.0);
    const double baseSens = isAcoustic ? m_sonarSensitivity : m_radarGain;
    const double clutterPenalty = isAcoustic ? (m_seaClutter * 0.15) : (m_seaClutter * 0.25);
    const double raw = (baseSens * 0.65) + (1.0 - ratio) * 45.0 - clutterPenalty;
    return qBound(5, qRound(raw), 99);
}

bool RadarEngine::beamCrossedBearing(double prevAngle, double newAngle, double targetBearingDeg)
{
    const double b = CoordinateEngine::normalizeAngle360(targetBearingDeg);
    if (prevAngle <= newAngle)
        return (b >= prevAngle && b <= newAngle);
    return (b >= prevAngle || b <= newAngle);
}

void RadarEngine::rebuildWaveforms(double phaseSec, int activeTargetCount, double selectedTargetRangeNM)
{
    const double gainFactor = m_radarGain / 100.0;
    const double clutterFactor = m_seaClutter / 100.0;
    const double sonarFactor = m_sonarSensitivity / 100.0;

    m_noiseFloorDbm = -96.0 + clutterFactor * 12.0 - gainFactor * 3.0;
    const double targetEchoBoost = (activeTargetCount > 0) ? (18.0 + gainFactor * 14.0 - qMin(12.0, selectedTargetRangeNM * 0.08)) : 2.0;
    m_snrDb = qBound(3.5, targetEchoBoost - clutterFactor * 9.0 + 0.6 * std::sin(phaseSec * 1.7), 42.0);
    m_signalStrengthDbm = m_noiseFloorDbm + m_snrDb;
    m_clutterLevelPct = m_seaClutter;
    m_detectionQualityPct = qBound(15, qRound(55.0 + gainFactor * 42.0 - clutterFactor * 24.0), 99);

    m_aScopeSamples.clear();
    const int bins = 40;
    const int targetBin1 = qBound(3, qRound((selectedTargetRangeNM / 128.0) * (bins - 4)), bins - 3);
    const int targetBin2 = (targetBin1 + 11) % (bins - 4) + 2;

    for (int i = 0; i < bins; ++i) {
        const double nearClutter = (i < 6) ? (0.35 * clutterFactor * (1.0 - i / 6.0)) : 0.0;
        const double noise = 0.06 + 0.08 * clutterFactor + 0.04 * std::abs(std::sin(phaseSec * 3.1 + i * 1.37));
        double echo = 0.0;
        if (i == targetBin1) echo = 0.45 + 0.45 * gainFactor;
        else if (qAbs(i - targetBin1) == 1) echo = 0.18 * gainFactor;
        if (activeTargetCount > 1 && i == targetBin2) echo = qMax(echo, 0.35 + 0.35 * gainFactor);

        const double val = qBound(0.02, noise + nearClutter + echo, 0.98);
        m_aScopeSamples.append(val);
    }

    m_sonarSpectrumSamples.clear();
    const int sBins = 32;
    for (int i = 0; i < sBins; ++i) {
        const double base = 0.12 + 0.06 * std::sin(phaseSec * 2.1 + i * 0.7);
        const double narrow1 = (i == 9) ? (0.45 * sonarFactor) : ((i == 8 || i == 10) ? 0.16 * sonarFactor : 0.0);
        const double narrow2 = (i == 17) ? (0.58 * sonarFactor) : ((i == 16 || i == 18) ? 0.20 * sonarFactor : 0.0);
        const double narrow3 = (i == 24) ? (0.36 * sonarFactor) : 0.0;
        m_sonarSpectrumSamples.append(qBound(0.05, base + narrow1 + narrow2 + narrow3, 0.96));
    }
}
