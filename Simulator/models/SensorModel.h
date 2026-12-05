#ifndef SENSORMODEL_H
#define SENSORMODEL_H

#include <QAbstractListModel>
#include <QStringList>
#include <QVariantMap>
#include <QVector>

struct SensorItem
{
    QString id;
    QString shortName;
    QString fullName;
    QString description;
    bool enabled;
    bool isAcoustic;
    QString operatingMode;
    QStringList modeOptions;
    double maxRangeNM;
    QString frequencyBand;
    QStringList bandOptions;
    int gain;
    int sensitivity;
    int updateIntervalMs;
    int prfHz;
    double sectorStartDeg;
    double sectorEndDeg;
    QString health;
    QString commStatus;
    QString protocol;
};

/**
 * @brief QAbstractListModel managing the seven simulated tactical sensor channels.
 */
class SensorModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount CONSTANT)
    Q_PROPERTY(int onlineCount READ onlineCount NOTIFY sensorsChanged)

public:
    enum SensorRoles {
        IdRole = Qt::UserRole + 1,
        ShortNameRole,
        FullNameRole,
        DescriptionRole,
        EnabledRole,
        IsAcousticRole,
        OperatingModeRole,
        ModeOptionsRole,
        MaxRangeRole,
        FrequencyBandRole,
        BandOptionsRole,
        GainRole,
        SensitivityRole,
        UpdateIntervalMsRole,
        PrfHzRole,
        SectorStartRole,
        SectorEndRole,
        HealthRole,
        CommStatusRole,
        ProtocolRole
    };

    explicit SensorModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int onlineCount() const;

    Q_INVOKABLE bool isSensorEnabled(const QString &id) const;
    Q_INVOKABLE void setSensorEnabled(const QString &id, bool enabled);
    Q_INVOKABLE void toggleSensor(const QString &id);
    Q_INVOKABLE QVariantMap getSensorMap(const QString &id) const;

    double sensorMaxRange(const QString &id) const;
    int sensorUpdateIntervalMs(const QString &id) const;
    bool isSensorAcoustic(const QString &id) const;

    QString validateAndApplyConfig(const QString &id, const QVariantMap &cfg);
    bool resetDefaults(const QString &id);
    void setCommStatus(const QString &id, const QString &status);

signals:
    void sensorsChanged();
    void sensorToggled(const QString &id, bool enabled);

private:
    void initDefaults();
    int indexOfId(const QString &id) const;
    QVariantMap itemToMap(const SensorItem &s) const;

    QVector<SensorItem> m_sensors;
    QVector<SensorItem> m_defaults;
};

#endif // SENSORMODEL_H
