#ifndef RADARENGINE_H
#define RADARENGINE_H

#include <QObject>
#include <QVariantList>

/**
 * @brief Simulates radar sweep kinematics, RF/acoustic signal diagnostics, and detection quality.
 */
class RadarEngine : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double sweepAngle READ sweepAngle NOTIFY sweepUpdated)
    Q_PROPERTY(double sweepRpm READ sweepRpm WRITE setSweepRpm NOTIFY parametersChanged)
    Q_PROPERTY(int radarGain READ radarGain WRITE setRadarGain NOTIFY parametersChanged)
    Q_PROPERTY(int seaClutter READ seaClutter WRITE setSeaClutter NOTIFY parametersChanged)
    Q_PROPERTY(int sonarSensitivity READ sonarSensitivity WRITE setSonarSensitivity NOTIFY parametersChanged)
    Q_PROPERTY(int prfHz READ prfHz WRITE setPrfHz NOTIFY parametersChanged)
    Q_PROPERTY(double pulseWidthUs READ pulseWidthUs WRITE setPulseWidthUs NOTIFY parametersChanged)
    Q_PROPERTY(int soundSpeedMs READ soundSpeedMs WRITE setSoundSpeedMs NOTIFY parametersChanged)
    Q_PROPERTY(QString ductLayer READ ductLayer WRITE setDuctLayer NOTIFY parametersChanged)

    Q_PROPERTY(double signalStrengthDbm READ signalStrengthDbm NOTIFY diagnosticsUpdated)
    Q_PROPERTY(double snrDb READ snrDb NOTIFY diagnosticsUpdated)
    Q_PROPERTY(double noiseFloorDbm READ noiseFloorDbm NOTIFY diagnosticsUpdated)
    Q_PROPERTY(int clutterLevelPct READ clutterLevelPct NOTIFY diagnosticsUpdated)
    Q_PROPERTY(int detectionQualityPct READ detectionQualityPct NOTIFY diagnosticsUpdated)
    Q_PROPERTY(QString seaStateLabel READ seaStateLabel NOTIFY diagnosticsUpdated)
    Q_PROPERTY(QVariantList aScopeSamples READ aScopeSamples NOTIFY diagnosticsUpdated)
    Q_PROPERTY(QVariantList sonarSpectrumSamples READ sonarSpectrumSamples NOTIFY diagnosticsUpdated)

public:
    explicit RadarEngine(QObject *parent = nullptr);

    double sweepAngle() const;
    double sweepRpm() const;
    void setSweepRpm(double rpm);

    int radarGain() const;
    void setRadarGain(int gain);

    int seaClutter() const;
    void setSeaClutter(int clutter);

    int sonarSensitivity() const;
    void setSonarSensitivity(int sens);

    int prfHz() const;
    void setPrfHz(int prf);

    double pulseWidthUs() const;
    void setPulseWidthUs(double us);

    int soundSpeedMs() const;
    void setSoundSpeedMs(int svp);

    QString ductLayer() const;
    void setDuctLayer(const QString &layer);

    double signalStrengthDbm() const;
    double snrDb() const;
    double noiseFloorDbm() const;
    int clutterLevelPct() const;
    int detectionQualityPct() const;
    QString seaStateLabel() const;
    QVariantList aScopeSamples() const;
    QVariantList sonarSpectrumSamples() const;

    /**
     * @brief Advances the sweep beam and refreshes simulated RF/acoustic waveform metrics.
     * @return True if the sweep wrapped past 0 deg, or crossed a sector boundary.
     */
    bool step(double simDtSeconds, int activeTargetCount, double selectedTargetRangeNM);

    /**
     * @brief Computes simulated detection probability (0..100) for a contact.
     */
    int evaluateDetectionQuality(double rangeNM, double maxSensorRangeNM, bool isAcoustic, bool sensorEnabled) const;

    /**
     * @brief Checks whether the sweep beam crossed targetBearingDeg between prevAngle and newAngle.
     */
    static bool beamCrossedBearing(double prevAngle, double newAngle, double targetBearingDeg);

signals:
    void sweepUpdated();
    void parametersChanged();
    void diagnosticsUpdated();

private:
    void rebuildWaveforms(double phaseSec, int activeTargetCount, double selectedTargetRangeNM);

    double m_sweepAngle;
    double m_prevSweepAngle;
    double m_sweepRpm;
    int m_radarGain;
    int m_seaClutter;
    int m_sonarSensitivity;
    int m_prfHz;
    double m_pulseWidthUs;
    int m_soundSpeedMs;
    QString m_ductLayer;

    double m_signalStrengthDbm;
    double m_snrDb;
    double m_noiseFloorDbm;
    int m_clutterLevelPct;
    int m_detectionQualityPct;
    double m_phaseSec;
    QVariantList m_aScopeSamples;
    QVariantList m_sonarSpectrumSamples;
};

#endif // RADARENGINE_H
