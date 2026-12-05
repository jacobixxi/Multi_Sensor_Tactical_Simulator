#include "SettingsManager.h"

SettingsManager::SettingsManager(QObject *parent)
    : QObject(parent)
    , m_settings(QStringLiteral("TacticalSim"), QStringLiteral("Simulator"))
    , m_darkTheme(m_settings.value(QStringLiteral("ui/darkTheme"), true).toBool())
{
}

bool SettingsManager::darkTheme() const
{
    return m_darkTheme;
}

void SettingsManager::setDarkTheme(bool dark)
{
    if (m_darkTheme == dark)
        return;
    m_darkTheme = dark;
    m_settings.setValue(QStringLiteral("ui/darkTheme"), dark);
    emit darkThemeChanged();
}

int SettingsManager::rangeExp() const
{
    return qBound(-1, m_settings.value(QStringLiteral("scope/rangeExp"), 6).toInt(), 12);
}

void SettingsManager::setRangeExp(int exp)
{
    m_settings.setValue(QStringLiteral("scope/rangeExp"), qBound(-1, exp, 12));
}

bool SettingsManager::showLabels() const
{
    return m_settings.value(QStringLiteral("scope/showLabels"), true).toBool();
}

void SettingsManager::setShowLabels(bool show)
{
    m_settings.setValue(QStringLiteral("scope/showLabels"), show);
}

bool SettingsManager::showVectors() const
{
    return m_settings.value(QStringLiteral("scope/showVectors"), true).toBool();
}

void SettingsManager::setShowVectors(bool show)
{
    m_settings.setValue(QStringLiteral("scope/showVectors"), show);
}

bool SettingsManager::showBearings() const
{
    return m_settings.value(QStringLiteral("scope/showBearings"), true).toBool();
}

void SettingsManager::setShowBearings(bool show)
{
    m_settings.setValue(QStringLiteral("scope/showBearings"), show);
}

bool SettingsManager::showRings() const
{
    return m_settings.value(QStringLiteral("scope/showRings"), false).toBool();
}

void SettingsManager::setShowRings(bool show)
{
    m_settings.setValue(QStringLiteral("scope/showRings"), show);
}

bool SettingsManager::showGrid() const
{
    return m_settings.value(QStringLiteral("scope/showGrid"), false).toBool();
}

void SettingsManager::setShowGrid(bool show)
{
    m_settings.setValue(QStringLiteral("scope/showGrid"), show);
}

bool SettingsManager::northUp() const
{
    return m_settings.value(QStringLiteral("scope/northUp"), true).toBool();
}

void SettingsManager::setNorthUp(bool north)
{
    m_settings.setValue(QStringLiteral("scope/northUp"), north);
}
