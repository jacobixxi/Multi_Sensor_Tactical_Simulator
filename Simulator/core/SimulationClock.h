#ifndef SIMULATIONCLOCK_H
#define SIMULATIONCLOCK_H

#include <QObject>
#include <QDateTime>
#include <QString>

/**
 * @brief Maintains the deterministic simulation UTC clock and time scaling.
 */
class SimulationClock : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool running READ isRunning WRITE setRunning NOTIFY runningChanged)
    Q_PROPERTY(double speedMultiplier READ speedMultiplier WRITE setSpeedMultiplier NOTIFY speedMultiplierChanged)
    Q_PROPERTY(QString utcString READ utcString NOTIFY timeChanged)
    Q_PROPERTY(double elapsedSimSeconds READ elapsedSimSeconds NOTIFY timeChanged)

public:
    explicit SimulationClock(QObject *parent = nullptr);

    bool isRunning() const;
    void setRunning(bool running);

    double speedMultiplier() const;
    void setSpeedMultiplier(double multiplier);

    QDateTime currentUtc() const;
    void setCurrentUtc(const QDateTime &utc);
    bool setUtcFromString(const QString &utcText);

    QString utcString() const;
    double elapsedSimSeconds() const;

    /**
     * @brief Advances the simulation clock by realDtSeconds * speedMultiplier when running.
     * @return Effective simulated delta time in seconds (0.0 if paused).
     */
    double advance(double realDtSeconds);
    void reset(const QDateTime &startUtc);

signals:
    void runningChanged();
    void speedMultiplierChanged();
    void timeChanged();

private:
    bool m_running;
    double m_speedMultiplier;
    double m_elapsedSimSeconds;
    QDateTime m_currentUtc;
};

#endif // SIMULATIONCLOCK_H
