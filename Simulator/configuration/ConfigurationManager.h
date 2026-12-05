#ifndef CONFIGURATIONMANAGER_H
#define CONFIGURATIONMANAGER_H

#include <QObject>
#include <QVariantList>
#include <QVariantMap>

class SensorModel;
class WeaponModel;

/**
 * @brief Handles configuration validation and JSON scenario file persistence.
 */
class ConfigurationManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList savedScenarios READ savedScenarios NOTIFY scenariosChanged)

public:
    explicit ConfigurationManager(SensorModel *sensorModel,
                                  WeaponModel *weaponModel,
                                  QObject *parent = nullptr);

    QVariantList savedScenarios() const;

    QString scenariosDirectory() const;
    void ensureExampleScenarios();
    void refreshScenarioList();

    Q_INVOKABLE QString applySensorConfig(const QString &sensorId, const QVariantMap &cfg);
    Q_INVOKABLE bool resetSensorConfig(const QString &sensorId);

    Q_INVOKABLE QString applyWeaponConfig(const QString &weaponId, const QVariantMap &cfg);
    Q_INVOKABLE bool resetWeaponConfig(const QString &weaponId);

    bool saveScenarioJson(const QString &name,
                          const QString &description,
                          const QVariantList &tracks,
                          QString *errorOut = nullptr);

    QVariantMap loadScenarioJson(const QString &nameOrFile, QString *errorOut = nullptr) const;
    bool deleteScenarioJson(const QString &nameOrFile);

signals:
    void scenariosChanged();

private:
    QString sanitizeFileName(const QString &name) const;
    QVariantMap parseScenarioFile(const QString &filePath) const;

    SensorModel *m_sensorModel;
    WeaponModel *m_weaponModel;
    QVariantList m_savedScenarios;
};

#endif // CONFIGURATIONMANAGER_H
