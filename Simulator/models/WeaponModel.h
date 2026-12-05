#ifndef WEAPONMODEL_H
#define WEAPONMODEL_H

#include <QAbstractListModel>
#include <QStringList>
#include <QVariantMap>
#include <QVector>

/**
 * @brief Non-operational simulated launcher status & configuration item.
 */
struct WeaponItem
{
    QString id;
    QString shortName;
    QString fullName;
    QString description;
    bool enabled;
    QString safetyState; // ARMED, SAFE / INHIBIT, SIMULATION
    QString health;
    int ammoCount;
    QString ammoUnit;
    double maxRangeNM;
    QString operatingMode;
    QStringList modeOptions;
    QString frequencyOrCaliber;
    int updateIntervalMs;
    QString protocol;
};

/**
 * @brief QAbstractListModel managing simulated non-operational launcher bay configurations.
 */
class WeaponModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount CONSTANT)

public:
    enum WeaponRoles {
        IdRole = Qt::UserRole + 1,
        ShortNameRole,
        FullNameRole,
        DescriptionRole,
        EnabledRole,
        SafetyStateRole,
        HealthRole,
        AmmoCountRole,
        AmmoUnitRole,
        AmmoSummaryRole,
        MaxRangeRole,
        OperatingModeRole,
        ModeOptionsRole,
        FrequencyCaliberRole,
        UpdateIntervalMsRole,
        ProtocolRole
    };

    explicit WeaponModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE QVariantMap getWeaponMap(const QString &id) const;
    Q_INVOKABLE void setWeaponEnabled(const QString &id, bool enabled);

    QString validateAndApplyConfig(const QString &id, const QVariantMap &cfg);
    bool resetDefaults(const QString &id);

signals:
    void weaponsChanged();

private:
    void initDefaults();
    int indexOfId(const QString &id) const;
    QVariantMap itemToMap(const WeaponItem &w) const;

    QVector<WeaponItem> m_weapons;
    QVector<WeaponItem> m_defaults;
};

#endif // WEAPONMODEL_H
