#include "SimulationClock.h"

#include <QTime>
#include <QtMath>

SimulationClock::SimulationClock(QObject *parent)
    : QObject(parent)
    , m_running(true)
    , m_speedMultiplier(1.0)
    , m_elapsedSimSeconds(0.0)
    , m_currentUtc(QDate(2026, 12, 5), QTime(12, 15, 40), Qt::UTC)
{
}

bool SimulationClock::isRunning() const
{
    return m_running;
}

void SimulationClock::setRunning(bool running)
{
    if (m_running == running)
        return;
    m_running = running;
    emit runningChanged();
}

double SimulationClock::speedMultiplier() const
{
    return m_speedMultiplier;
}

void SimulationClock::setSpeedMultiplier(double multiplier)
{
    const double clamped = qBound(0.25, multiplier, 32.0);
    if (qFuzzyCompare(m_speedMultiplier, clamped))
        return;
    m_speedMultiplier = clamped;
    emit speedMultiplierChanged();
}

QDateTime SimulationClock::currentUtc() const
{
    return m_currentUtc;
}

void SimulationClock::setCurrentUtc(const QDateTime &utc)
{
    if (!utc.isValid())
        return;
    m_currentUtc = utc.toUTC();
    emit timeChanged();
}

bool SimulationClock::setUtcFromString(const QString &utcText)
{
    QString cleaned = utcText.trimmed().toUpper();
    if (cleaned.endsWith(QLatin1Char('Z')))
        cleaned.chop(1);

    const QTime parsed = QTime::fromString(cleaned, QStringLiteral("HH:mm:ss"));
    if (!parsed.isValid())
        return false;

    m_currentUtc.setTime(parsed);
    emit timeChanged();
    return true;
}

QString SimulationClock::utcString() const
{
    return m_currentUtc.time().toString(QStringLiteral("HH:mm:ss")) + QLatin1Char('Z');
}

double SimulationClock::elapsedSimSeconds() const
{
    return m_elapsedSimSeconds;
}

double SimulationClock::advance(double realDtSeconds)
{
    if (!m_running || realDtSeconds <= 0.0)
        return 0.0;

    const double simDt = realDtSeconds * m_speedMultiplier;
    m_elapsedSimSeconds += simDt;
    const qint64 addMs = qRound64(simDt * 1000.0);
    m_currentUtc = m_currentUtc.addMSecs(addMs);
    emit timeChanged();
    return simDt;
}

void SimulationClock::reset(const QDateTime &startUtc)
{
    m_elapsedSimSeconds = 0.0;
    if (startUtc.isValid())
        m_currentUtc = startUtc.toUTC();
    emit timeChanged();
}
