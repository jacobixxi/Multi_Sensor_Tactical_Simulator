#include "WeaponModel.h"

WeaponModel::WeaponModel(QObject *parent)
    : QAbstractListModel(parent)
{
    initDefaults();
}

void WeaponModel::initDefaults()
{
    m_defaults.clear();

    m_defaults.append({
        QStringLiteral("VLS_SAM"),
        QStringLiteral("Mk 41 VLS"),
        QStringLiteral("Mk 41 VLS — SM-2 / ESSM"),
        QStringLiteral("Simulated Vertical Launching System Status & Configuration (Non-Operational)"),
        true,
        QStringLiteral("ARMED"),
        QStringLiteral("NOMINAL"),
        48, QStringLiteral("CELLS READY"),
        90.0,
        QStringLiteral("Semi-Auto (Doctrine)"),
        {QStringLiteral("Semi-Auto (Doctrine)"), QStringLiteral("Simulation Standby"), QStringLiteral("Doctrine Inhibit")},
        QStringLiteral("X-Band Illuminator Sim"),
        500,
        QStringLiteral("SIM-WCS / UDP:6010 (SIM)")
    });

    m_defaults.append({
        QStringLiteral("SSM_HARPOON"),
        QStringLiteral("RGM-84 Harpoon"),
        QStringLiteral("RGM-84 — Harpoon SSM"),
        QStringLiteral("Simulated Over-the-Horizon Surface Launcher Status (Non-Operational)"),
        true,
        QStringLiteral("SAFE / INHIBIT"),
        QStringLiteral("NOMINAL"),
        8, QStringLiteral("CANISTERS"),
        67.0,
        QStringLiteral("Sea-Skimming (Sim)"),
        {QStringLiteral("Sea-Skimming (Sim)"), QStringLiteral("BOL Profile (Sim)"), QStringLiteral("Standby")},
        QStringLiteral("J-Band Seeker Sim"),
        1000,
        QStringLiteral("HSCLCS / UDP:6012 (SIM)")
    });

    m_defaults.append({
        QStringLiteral("NAVAL_GUN"),
        QStringLiteral("Mk 45 5\"/62 Naval Gun"),
        QStringLiteral("Mk 45 — 5\"/62 Naval Gun"),
        QStringLiteral("Simulated Dual-Purpose Deck Mount Status (Non-Operational)"),
        true,
        QStringLiteral("SAFE / INHIBIT"),
        QStringLiteral("NOMINAL"),
        420, QStringLiteral("RDS"),
        13.0,
        QStringLiteral("Surface Direct (Sim)"),
        {QStringLiteral("Surface Direct (Sim)"), QStringLiteral("AAW Proximity (Sim)"), QStringLiteral("Train Safe")},
        QStringLiteral("127 mm / 5-inch"),
        500,
        QStringLiteral("GFCS-MK160 / UDP:6020 (SIM)")
    });

    m_defaults.append({
        QStringLiteral("TORPEDO"),
        QStringLiteral("Mk 32 Torpedo"),
        QStringLiteral("Mk 32 — SVTT Torpedo"),
        QStringLiteral("Simulated Triple-Tube ASW Launcher Status (Non-Operational)"),
        true,
        QStringLiteral("ARMED"),
        QStringLiteral("NOMINAL"),
        6, QStringLiteral("TUBES"),
        6.0,
        QStringLiteral("Shallow / Littoral (Sim)"),
        {QStringLiteral("Shallow / Littoral (Sim)"), QStringLiteral("Deep Ocean (Sim)"), QStringLiteral("Tube Safe")},
        QStringLiteral("324 mm Acoustic Sim"),
        1000,
        QStringLiteral("USW-FCS / UDP:6030 (SIM)")
    });

    m_defaults.append({
        QStringLiteral("CIWS"),
        QStringLiteral("Phalanx CIWS"),
        QStringLiteral("Phalanx CIWS — 20mm"),
        QStringLiteral("Simulated Close-In Point Defense Status (Non-Operational)"),
        true,
        QStringLiteral("ARMED"),
        QStringLiteral("NOMINAL"),
        1550, QStringLiteral("RDS"),
        2.0,
        QStringLiteral("AAW Auto (Sim)"),
        {QStringLiteral("AAW Auto (Sim)"), QStringLiteral("Surface Mode (Sim)"), QStringLiteral("Hold Safe")},
        QStringLiteral("Ku-Band / 20 mm"),
        250,
        QStringLiteral("CIWS-BUS / UDP:6040 (SIM)")
    });

    m_weapons = m_defaults;
}

int WeaponModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_weapons.size();
}

QVariant WeaponModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_weapons.size())
        return QVariant();

    const WeaponItem &w = m_weapons.at(index.row());
    switch (role) {
    case IdRole: return w.id;
    case ShortNameRole: return w.shortName;
    case FullNameRole: return w.fullName;
    case DescriptionRole: return w.description;
    case EnabledRole: return w.enabled;
    case SafetyStateRole: return w.safetyState;
    case HealthRole: return w.health;
    case AmmoCountRole: return w.ammoCount;
    case AmmoUnitRole: return w.ammoUnit;
    case AmmoSummaryRole:
        return QStringLiteral("%1 %2 · %3 NM").arg(w.ammoCount).arg(w.ammoUnit).arg(w.maxRangeNM, 0, 'f', 0);
    case MaxRangeRole: return w.maxRangeNM;
    case OperatingModeRole: return w.operatingMode;
    case ModeOptionsRole: return w.modeOptions;
    case FrequencyCaliberRole: return w.frequencyOrCaliber;
    case UpdateIntervalMsRole: return w.updateIntervalMs;
    case ProtocolRole: return w.protocol;
    default: return QVariant();
    }
}

QHash<int, QByteArray> WeaponModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "weaponId";
    roles[ShortNameRole] = "shortName";
    roles[FullNameRole] = "fullName";
    roles[DescriptionRole] = "description";
    roles[EnabledRole] = "enabled";
    roles[SafetyStateRole] = "safetyState";
    roles[HealthRole] = "health";
    roles[AmmoCountRole] = "ammoCount";
    roles[AmmoUnitRole] = "ammoUnit";
    roles[AmmoSummaryRole] = "ammoSummary";
    roles[MaxRangeRole] = "maxRangeNM";
    roles[OperatingModeRole] = "operatingMode";
    roles[ModeOptionsRole] = "modeOptions";
    roles[FrequencyCaliberRole] = "frequencyCaliber";
    roles[UpdateIntervalMsRole] = "updateIntervalMs";
    roles[ProtocolRole] = "protocol";
    return roles;
}

int WeaponModel::indexOfId(const QString &id) const
{
    for (int i = 0; i < m_weapons.size(); ++i) {
        if (m_weapons.at(i).id == id)
            return i;
    }
    return -1;
}

QVariantMap WeaponModel::getWeaponMap(const QString &id) const
{
    const int idx = indexOfId(id);
    return (idx >= 0) ? itemToMap(m_weapons.at(idx)) : QVariantMap();
}

void WeaponModel::setWeaponEnabled(const QString &id, bool enabled)
{
    const int idx = indexOfId(id);
    if (idx < 0 || m_weapons.at(idx).enabled == enabled)
        return;

    m_weapons[idx].enabled = enabled;
    m_weapons[idx].health = enabled ? QStringLiteral("NOMINAL") : QStringLiteral("OFFLINE");
    if (!enabled)
        m_weapons[idx].safetyState = QStringLiteral("SAFE / INHIBIT");

    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
    emit weaponsChanged();
}

QString WeaponModel::validateAndApplyConfig(const QString &id, const QVariantMap &cfg)
{
    const int idx = indexOfId(id);
    if (idx < 0)
        return QStringLiteral("Unknown launcher ID.");

    const double maxRange = cfg.value(QStringLiteral("maxRangeNM"), m_weapons[idx].maxRangeNM).toDouble();
    if (maxRange < 0.5 || maxRange > 500.0)
        return QStringLiteral("Simulated max range must be between 0.5 and 500 NM.");

    const int ammo = cfg.value(QStringLiteral("ammoCount"), m_weapons[idx].ammoCount).toInt();
    if (ammo < 0 || ammo > 10000)
        return QStringLiteral("Simulated capacity/ammunition must be between 0 and 10000.");

    const int interval = cfg.value(QStringLiteral("updateIntervalMs"), m_weapons[idx].updateIntervalMs).toInt();
    if (interval < 100 || interval > 10000)
        return QStringLiteral("Status update interval must be between 100 and 10000 ms.");

    const QString protocol = cfg.value(QStringLiteral("protocol"), m_weapons[idx].protocol).toString().trimmed();
    if (protocol.isEmpty())
        return QStringLiteral("Simulation bus protocol cannot be empty.");

    WeaponItem &w = m_weapons[idx];
    if (cfg.contains(QStringLiteral("enabled"))) {
        w.enabled = cfg.value(QStringLiteral("enabled")).toBool();
        w.health = w.enabled ? QStringLiteral("NOMINAL") : QStringLiteral("OFFLINE");
    }
    if (cfg.contains(QStringLiteral("safetyState")))
        w.safetyState = w.enabled ? cfg.value(QStringLiteral("safetyState")).toString() : QStringLiteral("SAFE / INHIBIT");
    if (cfg.contains(QStringLiteral("operatingMode")))
        w.operatingMode = cfg.value(QStringLiteral("operatingMode")).toString();
    if (cfg.contains(QStringLiteral("frequencyCaliber")))
        w.frequencyOrCaliber = cfg.value(QStringLiteral("frequencyCaliber")).toString();
    if (cfg.contains(QStringLiteral("health")) && w.enabled)
        w.health = cfg.value(QStringLiteral("health")).toString();

    w.maxRangeNM = maxRange;
    w.ammoCount = ammo;
    w.updateIntervalMs = interval;
    w.protocol = protocol;

    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
    emit weaponsChanged();
    return QString();
}

bool WeaponModel::resetDefaults(const QString &id)
{
    const int idx = indexOfId(id);
    if (idx < 0 || idx >= m_defaults.size())
        return false;

    m_weapons[idx] = m_defaults.at(idx);
    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
    emit weaponsChanged();
    return true;
}

QVariantMap WeaponModel::itemToMap(const WeaponItem &w) const
{
    QVariantMap m;
    m.insert(QStringLiteral("id"), w.id);
    m.insert(QStringLiteral("shortName"), w.shortName);
    m.insert(QStringLiteral("fullName"), w.fullName);
    m.insert(QStringLiteral("description"), w.description);
    m.insert(QStringLiteral("enabled"), w.enabled);
    m.insert(QStringLiteral("safetyState"), w.safetyState);
    m.insert(QStringLiteral("health"), w.health);
    m.insert(QStringLiteral("ammoCount"), w.ammoCount);
    m.insert(QStringLiteral("ammoUnit"), w.ammoUnit);
    m.insert(QStringLiteral("maxRangeNM"), w.maxRangeNM);
    m.insert(QStringLiteral("operatingMode"), w.operatingMode);
    m.insert(QStringLiteral("modeOptions"), w.modeOptions);
    m.insert(QStringLiteral("frequencyCaliber"), w.frequencyOrCaliber);
    m.insert(QStringLiteral("updateIntervalMs"), w.updateIntervalMs);
    m.insert(QStringLiteral("protocol"), w.protocol);
    return m;
}
