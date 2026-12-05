#include "ConfigurationManager.h"
#include "models/SensorModel.h"
#include "models/WeaponModel.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegExp>
#include <QStandardPaths>

ConfigurationManager::ConfigurationManager(SensorModel *sensorModel,
                                           WeaponModel *weaponModel,
                                           QObject *parent)
    : QObject(parent)
    , m_sensorModel(sensorModel)
    , m_weaponModel(weaponModel)
{
    ensureExampleScenarios();
    refreshScenarioList();
}

QVariantList ConfigurationManager::savedScenarios() const
{
    return m_savedScenarios;
}

QString ConfigurationManager::scenariosDirectory() const
{
    const QStringList candidates = {
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + QStringLiteral("/scenarios"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/scenarios"),
        QStandardPaths::writableLocation(QStandardPaths::TempLocation) + QStringLiteral("/Simulator/scenarios")
    };

    for (const QString &path : candidates) {
        if (path.isEmpty())
            continue;
        QDir dir(path);
        if (!dir.exists() && !dir.mkpath(QStringLiteral(".")))
            continue;
        const QString probe = dir.absoluteFilePath(QStringLiteral(".write_test"));
        QFile f(probe);
        if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            f.close();
            QFile::remove(probe);
            return dir.absolutePath();
        }
    }
    return QDir::currentPath() + QStringLiteral("/scenarios");
}

void ConfigurationManager::ensureExampleScenarios()
{
    const QString targetDir = scenariosDirectory();
    const QStringList bundledDirs = {
        QCoreApplication::applicationDirPath() + QStringLiteral("/scenarios"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/../scenarios"),
        QDir::currentPath() + QStringLiteral("/scenarios"),
        QStringLiteral(":/scenarios")
    };

    for (const QString &srcPath : bundledDirs) {
        QDir src(srcPath);
        if (!src.exists())
            continue;
        const QStringList files = src.entryList(QStringList() << QStringLiteral("*.json"), QDir::Files);
        for (const QString &f : files) {
            const QString dstFile = targetDir + QLatin1Char('/') + f;
            if (!QFile::exists(dstFile)) {
                QFile::copy(src.absoluteFilePath(f), dstFile);
                QFile::setPermissions(dstFile, QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ReadGroup);
            }
        }
    }
}

void ConfigurationManager::refreshScenarioList()
{
    m_savedScenarios.clear();
    QDir dir(scenariosDirectory());
    const QFileInfoList entries = dir.entryInfoList(QStringList() << QStringLiteral("*.json"), QDir::Files, QDir::Time);

    for (const QFileInfo &fi : entries) {
        const QVariantMap parsed = parseScenarioFile(fi.absoluteFilePath());
        if (!parsed.isEmpty())
            m_savedScenarios.append(parsed);
    }
    emit scenariosChanged();
}

QString ConfigurationManager::applySensorConfig(const QString &sensorId, const QVariantMap &cfg)
{
    if (!m_sensorModel)
        return QStringLiteral("Sensor model unavailable.");
    return m_sensorModel->validateAndApplyConfig(sensorId, cfg);
}

bool ConfigurationManager::resetSensorConfig(const QString &sensorId)
{
    return m_sensorModel ? m_sensorModel->resetDefaults(sensorId) : false;
}

QString ConfigurationManager::applyWeaponConfig(const QString &weaponId, const QVariantMap &cfg)
{
    if (!m_weaponModel)
        return QStringLiteral("Weapon model unavailable.");
    return m_weaponModel->validateAndApplyConfig(weaponId, cfg);
}

bool ConfigurationManager::resetWeaponConfig(const QString &weaponId)
{
    return m_weaponModel ? m_weaponModel->resetDefaults(weaponId) : false;
}

bool ConfigurationManager::saveScenarioJson(const QString &name,
                                            const QString &description,
                                            const QVariantList &tracks,
                                            QString *errorOut)
{
    const QString cleanName = name.trimmed();
    if (cleanName.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("Scenario name cannot be empty.");
        return false;
    }
    if (tracks.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("Scenario must contain at least one track.");
        return false;
    }

    QJsonArray arr;
    for (const QVariant &v : tracks) {
        arr.append(QJsonObject::fromVariantMap(v.toMap()));
    }

    QJsonObject root;
    root.insert(QStringLiteral("name"), cleanName);
    root.insert(QStringLiteral("description"), description.trimmed());
    root.insert(QStringLiteral("tracks"), arr);

    const QString fileName = sanitizeFileName(cleanName) + QStringLiteral(".json");
    const QString fullPath = scenariosDirectory() + QLatin1Char('/') + fileName;

    QFile f(fullPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (errorOut) *errorOut = QStringLiteral("Failed to write scenario file: %1").arg(f.errorString());
        return false;
    }
    f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    f.close();

    refreshScenarioList();
    return true;
}

QVariantMap ConfigurationManager::loadScenarioJson(const QString &nameOrFile, QString *errorOut) const
{
    for (const QVariant &v : m_savedScenarios) {
        const QVariantMap m = v.toMap();
        if (m.value(QStringLiteral("fileName")).toString() == nameOrFile
            || m.value(QStringLiteral("name")).toString().compare(nameOrFile, Qt::CaseInsensitive) == 0) {
            return m;
        }
    }

    const QString candidate = scenariosDirectory() + QLatin1Char('/') + sanitizeFileName(nameOrFile) + QStringLiteral(".json");
    if (QFile::exists(candidate))
        return parseScenarioFile(candidate);

    if (errorOut) *errorOut = QStringLiteral("Scenario '%1' not found.").arg(nameOrFile);
    return QVariantMap();
}

bool ConfigurationManager::deleteScenarioJson(const QString &nameOrFile)
{
    for (const QVariant &v : m_savedScenarios) {
        const QVariantMap m = v.toMap();
        if (m.value(QStringLiteral("fileName")).toString() == nameOrFile
            || m.value(QStringLiteral("name")).toString().compare(nameOrFile, Qt::CaseInsensitive) == 0) {
            const QString path = m.value(QStringLiteral("filePath")).toString();
            if (QFile::remove(path)) {
                refreshScenarioList();
                return true;
            }
        }
    }
    return false;
}

QString ConfigurationManager::sanitizeFileName(const QString &name) const
{
    QString s = name.toLower().trimmed();
    s.replace(QRegExp(QStringLiteral("[^a-z0-9_-]+")), QStringLiteral("_"));
    if (s.isEmpty())
        s = QStringLiteral("scenario");
    return s;
}

QVariantMap ConfigurationManager::parseScenarioFile(const QString &filePath) const
{
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly))
        return QVariantMap();

    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject())
        return QVariantMap();

    const QJsonObject obj = doc.object();
    const QJsonArray arr = obj.value(QStringLiteral("tracks")).toArray();
    QVariantList tracksList;
    for (const QJsonValue &val : arr) {
        if (val.isObject())
            tracksList.append(val.toObject().toVariantMap());
    }

    const QFileInfo fi(filePath);
    QVariantMap result;
    result.insert(QStringLiteral("name"), obj.value(QStringLiteral("name")).toString(fi.baseName()));
    result.insert(QStringLiteral("description"), obj.value(QStringLiteral("description")).toString());
    result.insert(QStringLiteral("trackCount"), tracksList.size());
    result.insert(QStringLiteral("tracks"), tracksList);
    result.insert(QStringLiteral("fileName"), fi.fileName());
    result.insert(QStringLiteral("filePath"), fi.absoluteFilePath());
    return result;
}
