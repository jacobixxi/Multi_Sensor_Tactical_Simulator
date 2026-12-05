#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QObject>
#include <QSettings>

/**
 * @brief Persists user preferences (theme, scope overlays, range scale) using QSettings.
 */
class SettingsManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY darkThemeChanged)

public:
    explicit SettingsManager(QObject *parent = nullptr);

    bool darkTheme() const;
    void setDarkTheme(bool dark);

    int rangeExp() const;
    void setRangeExp(int exp);

    bool showLabels() const;
    void setShowLabels(bool show);

    bool showVectors() const;
    void setShowVectors(bool show);

    bool showBearings() const;
    void setShowBearings(bool show);

    bool showRings() const;
    void setShowRings(bool show);

    bool showGrid() const;
    void setShowGrid(bool show);

    bool northUp() const;
    void setNorthUp(bool north);

signals:
    void darkThemeChanged();

private:
    QSettings m_settings;
    bool m_darkTheme;
};

#endif // SETTINGSMANAGER_H
