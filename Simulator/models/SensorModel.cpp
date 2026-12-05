#include "SensorModel.h"

SensorModel::SensorModel(QObject *parent)
    : QAbstractListModel(parent)
{
    initDefaults();
}

void SensorModel::initDefaults()
{
    m_defaults.clear();

    m_defaults.append({
        QStringLiteral("AIR_RDR"),
        QStringLiteral("Air Radar"),
        QStringLiteral("AN/SPY-1D — Air Search Radar"),
        QStringLiteral("Phased-Array 3D Volume Air & Missile Defense Radar (Simulated)"),
        true, false,
        QStringLiteral("Track-While-Scan"),
        {QStringLiteral("Track-While-Scan"), QStringLiteral("Volume Search"), QStringLiteral("Horizon Scan"), QStringLiteral("Burn-Through")},
        256.0,
        QStringLiteral("S-Band (2-4 GHz)"),
        {QStringLiteral("S-Band (2-4 GHz)"), QStringLiteral("L-Band (1-2 GHz)"), QStringLiteral("X-Band (8-12 GHz)")},
        78, 86, 1000, 1250, 0.0, 360.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("ASTERIX CAT-048 / UDP:5010")
    });

    m_defaults.append({
        QStringLiteral("SURF_RDR"),
        QStringLiteral("Surface Radar"),
        QStringLiteral("AN/SPS-67 — Surface Search Radar"),
        QStringLiteral("High-Resolution Maritime Surface & Periscope Detection Radar (Simulated)"),
        true, false,
        QStringLiteral("Surface Search"),
        {QStringLiteral("Surface Search"), QStringLiteral("Short Pulse"), QStringLiteral("Navigation"), QStringLiteral("Standby")},
        64.0,
        QStringLiteral("C-Band (4-8 GHz)"),
        {QStringLiteral("C-Band (4-8 GHz)"), QStringLiteral("X-Band (8-12 GHz)")},
        76, 82, 1200, 1600, 0.0, 360.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("NMEA-0183 / UDP:5011")
    });

    m_defaults.append({
        QStringLiteral("HULL_SNR"),
        QStringLiteral("Hull Sonar"),
        QStringLiteral("AN/SQS-53C — Hull Mounted Sonar"),
        QStringLiteral("Bow-Dome Active / Passive Low-Frequency Acoustic Array (Simulated)"),
        true, true,
        QStringLiteral("Active + Passive"),
        {QStringLiteral("Active + Passive"), QStringLiteral("Passive Listen Only"), QStringLiteral("Active Ping (FM)"), QStringLiteral("Active Ping (CW)")},
        32.0,
        QStringLiteral("LF Acoustic (3.5 kHz)"),
        {QStringLiteral("LF Acoustic (1-5 kHz)"), QStringLiteral("LF Acoustic (3.5 kHz)"), QStringLiteral("MF Acoustic (5-15 kHz)")},
        80, 84, 2000, 500, 0.0, 360.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("BINARY-ACOUSTIC / UDP:5020")
    });

    m_defaults.append({
        QStringLiteral("TOWED_SNR"),
        QStringLiteral("Towed Sonar"),
        QStringLiteral("AN/SQR-19 — Towed Array Sonar"),
        QStringLiteral("Passive Long-Range Broadband & Narrowband Acoustic Array (Simulated)"),
        true, true,
        QStringLiteral("LOFAR + DEMON"),
        {QStringLiteral("LOFAR + DEMON"), QStringLiteral("Broadband Bearing"), QStringLiteral("Bearing-Time Waterfall")},
        64.0,
        QStringLiteral("VLF Passive (0.1-2 kHz)"),
        {QStringLiteral("VLF Passive (0.1-2 kHz)"), QStringLiteral("LF Acoustic (1-5 kHz)")},
        88, 88, 2500, 250, 20.0, 340.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("BINARY-TOWED / UDP:5021")
    });

    m_defaults.append({
        QStringLiteral("ESM"),
        QStringLiteral("ESM / Passive"),
        QStringLiteral("AN/SLQ-32 — ESM / Passive EW"),
        QStringLiteral("Electronic Support Measures & Radar Warning Receiver (Simulated)"),
        true, false,
        QStringLiteral("Passive Intercept"),
        {QStringLiteral("Passive Intercept"), QStringLiteral("Emitter Library Match"), QStringLiteral("Standby")},
        256.0,
        QStringLiteral("0.5 - 40 GHz"),
        {QStringLiteral("0.5 - 40 GHz"), QStringLiteral("2 - 18 GHz"), QStringLiteral("Ka/Ku Band")},
        82, 90, 500, 1000, 0.0, 360.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("BINARY-EW / UDP:5030")
    });

    m_defaults.append({
        QStringLiteral("LINK16"),
        QStringLiteral("AIS / Link 16"),
        QStringLiteral("AIS / Link 16 — Tactical Data Link"),
        QStringLiteral("Simulated Joint Tactical Information Distribution & AIS Receiver"),
        true, false,
        QStringLiteral("Active Participant"),
        {QStringLiteral("Active Participant"), QStringLiteral("Receive Only"), QStringLiteral("Relay Monitor")},
        512.0,
        QStringLiteral("UHF (960-1215 MHz)"),
        {QStringLiteral("UHF (960-1215 MHz)"), QStringLiteral("VHF AIS (161.975 MHz)")},
        90, 95, 500, 2000, 0.0, 360.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("NMEA-AIS / UDP:5040")
    });

    m_defaults.append({
        QStringLiteral("BRG_SNR"),
        QStringLiteral("Bearing Sensor (DF / LOB)"),
        QStringLiteral("AN/BRD-7 — Bearing / DF Sensor"),
        QStringLiteral("Passive Direction-Finding & Line-of-Bearing (LOB) Plotter (Simulated)"),
        true, false,
        QStringLiteral("Continuous LOB"),
        {QStringLiteral("Continuous LOB"), QStringLiteral("Triangulation Fix"), QStringLiteral("Sector Scan")},
        256.0,
        QStringLiteral("2 MHz - 18 GHz"),
        {QStringLiteral("2 MHz - 18 GHz"), QStringLiteral("HF/VHF DF"), QStringLiteral("SHF ESM DF")},
        85, 92, 250, 800, 0.0, 360.0,
        QStringLiteral("NOMINAL"), QStringLiteral("SIMULATED"),
        QStringLiteral("DF-LOB / UDP:5050")
    });

    m_sensors = m_defaults;
}

int SensorModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_sensors.size();
}

QVariant SensorModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_sensors.size())
        return QVariant();

    const SensorItem &s = m_sensors.at(index.row());
    switch (role) {
    case IdRole: return s.id;
    case ShortNameRole: return s.shortName;
    case FullNameRole: return s.fullName;
    case DescriptionRole: return s.description;
    case EnabledRole: return s.enabled;
    case IsAcousticRole: return s.isAcoustic;
    case OperatingModeRole: return s.operatingMode;
    case ModeOptionsRole: return s.modeOptions;
    case MaxRangeRole: return s.maxRangeNM;
    case FrequencyBandRole: return s.frequencyBand;
    case BandOptionsRole: return s.bandOptions;
    case GainRole: return s.gain;
    case SensitivityRole: return s.sensitivity;
    case UpdateIntervalMsRole: return s.updateIntervalMs;
    case PrfHzRole: return s.prfHz;
    case SectorStartRole: return s.sectorStartDeg;
    case SectorEndRole: return s.sectorEndDeg;
    case HealthRole: return s.health;
    case CommStatusRole: return s.commStatus;
    case ProtocolRole: return s.protocol;
    default: return QVariant();
    }
}

QHash<int, QByteArray> SensorModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "sensorId";
    roles[ShortNameRole] = "shortName";
    roles[FullNameRole] = "fullName";
    roles[DescriptionRole] = "description";
    roles[EnabledRole] = "enabled";
    roles[IsAcousticRole] = "isAcoustic";
    roles[OperatingModeRole] = "operatingMode";
    roles[ModeOptionsRole] = "modeOptions";
    roles[MaxRangeRole] = "maxRangeNM";
    roles[FrequencyBandRole] = "frequencyBand";
    roles[BandOptionsRole] = "bandOptions";
    roles[GainRole] = "gain";
    roles[SensitivityRole] = "sensitivity";
    roles[UpdateIntervalMsRole] = "updateIntervalMs";
    roles[PrfHzRole] = "prfHz";
    roles[SectorStartRole] = "sectorStartDeg";
    roles[SectorEndRole] = "sectorEndDeg";
    roles[HealthRole] = "health";
    roles[CommStatusRole] = "commStatus";
    roles[ProtocolRole] = "protocol";
    return roles;
}

int SensorModel::onlineCount() const
{
    int count = 0;
    for (const SensorItem &s : m_sensors) {
        if (s.enabled) ++count;
    }
    return count;
}

int SensorModel::indexOfId(const QString &id) const
{
    for (int i = 0; i < m_sensors.size(); ++i) {
        if (m_sensors.at(i).id == id)
            return i;
    }
    return -1;
}

bool SensorModel::isSensorEnabled(const QString &id) const
{
    const int idx = indexOfId(id);
    return (idx >= 0) ? m_sensors.at(idx).enabled : false;
}

void SensorModel::setSensorEnabled(const QString &id, bool enabled)
{
    const int idx = indexOfId(id);
    if (idx < 0 || m_sensors.at(idx).enabled == enabled)
        return;

    m_sensors[idx].enabled = enabled;
    m_sensors[idx].health = enabled ? QStringLiteral("NOMINAL") : QStringLiteral("OFFLINE");
    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
    emit sensorsChanged();
    emit sensorToggled(id, enabled);
}

void SensorModel::toggleSensor(const QString &id)
{
    const int idx = indexOfId(id);
    if (idx >= 0)
        setSensorEnabled(id, !m_sensors.at(idx).enabled);
}

QVariantMap SensorModel::getSensorMap(const QString &id) const
{
    const int idx = indexOfId(id);
    if (idx < 0) return QVariantMap();
    return itemToMap(m_sensors.at(idx));
}

double SensorModel::sensorMaxRange(const QString &id) const
{
    const int idx = indexOfId(id);
    return (idx >= 0) ? m_sensors.at(idx).maxRangeNM : 64.0;
}

int SensorModel::sensorUpdateIntervalMs(const QString &id) const
{
    const int idx = indexOfId(id);
    return (idx >= 0) ? m_sensors.at(idx).updateIntervalMs : 1000;
}

bool SensorModel::isSensorAcoustic(const QString &id) const
{
    const int idx = indexOfId(id);
    return (idx >= 0) ? m_sensors.at(idx).isAcoustic : false;
}

QString SensorModel::validateAndApplyConfig(const QString &id, const QVariantMap &cfg)
{
    const int idx = indexOfId(id);
    if (idx < 0)
        return QStringLiteral("Unknown sensor ID.");

    const double maxRange = cfg.value(QStringLiteral("maxRangeNM"), m_sensors[idx].maxRangeNM).toDouble();
    if (maxRange < 0.5 || maxRange > 4096.0)
        return QStringLiteral("Max range must be between 0.5 and 4096 NM.");

    const int gain = cfg.value(QStringLiteral("gain"), m_sensors[idx].gain).toInt();
    if (gain < 0 || gain > 100)
        return QStringLiteral("Gain must be between 0% and 100%.");

    const int sens = cfg.value(QStringLiteral("sensitivity"), m_sensors[idx].sensitivity).toInt();
    if (sens < 0 || sens > 100)
        return QStringLiteral("Sensitivity must be between 0% and 100%.");

    const int interval = cfg.value(QStringLiteral("updateIntervalMs"), m_sensors[idx].updateIntervalMs).toInt();
    if (interval < 100 || interval > 10000)
        return QStringLiteral("Update interval must be between 100 and 10000 ms.");

    const int prf = cfg.value(QStringLiteral("prfHz"), m_sensors[idx].prfHz).toInt();
    if (prf < 50 || prf > 20000)
        return QStringLiteral("PRF must be between 50 and 20000 Hz.");

    const double secStart = cfg.value(QStringLiteral("sectorStartDeg"), m_sensors[idx].sectorStartDeg).toDouble();
    const double secEnd = cfg.value(QStringLiteral("sectorEndDeg"), m_sensors[idx].sectorEndDeg).toDouble();
    if (secStart < 0.0 || secStart >= 360.0 || secEnd < 0.0 || secEnd > 360.0)
        return QStringLiteral("Sector angles must be within 0..360 degrees.");

    const QString protocol = cfg.value(QStringLiteral("protocol"), m_sensors[idx].protocol).toString().trimmed();
    if (protocol.isEmpty())
        return QStringLiteral("Protocol cannot be empty.");

    SensorItem &s = m_sensors[idx];
    if (cfg.contains(QStringLiteral("enabled"))) {
        s.enabled = cfg.value(QStringLiteral("enabled")).toBool();
        s.health = s.enabled ? QStringLiteral("NOMINAL") : QStringLiteral("OFFLINE");
    }
    if (cfg.contains(QStringLiteral("operatingMode")))
        s.operatingMode = cfg.value(QStringLiteral("operatingMode")).toString();
    if (cfg.contains(QStringLiteral("frequencyBand")))
        s.frequencyBand = cfg.value(QStringLiteral("frequencyBand")).toString();
    if (cfg.contains(QStringLiteral("health")) && s.enabled)
        s.health = cfg.value(QStringLiteral("health")).toString();

    s.maxRangeNM = maxRange;
    s.gain = gain;
    s.sensitivity = sens;
    s.updateIntervalMs = interval;
    s.prfHz = prf;
    s.sectorStartDeg = secStart;
    s.sectorEndDeg = secEnd;
    s.protocol = protocol;

    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
    emit sensorsChanged();
    return QString();
}

bool SensorModel::resetDefaults(const QString &id)
{
    const int idx = indexOfId(id);
    if (idx < 0 || idx >= m_defaults.size())
        return false;

    m_sensors[idx] = m_defaults.at(idx);
    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
    emit sensorsChanged();
    emit sensorToggled(id, m_sensors[idx].enabled);
    return true;
}

void SensorModel::setCommStatus(const QString &id, const QString &status)
{
    const int idx = indexOfId(id);
    if (idx < 0) return;
    if (m_sensors[idx].commStatus == status) return;
    m_sensors[idx].commStatus = status;
    const QModelIndex mIdx = index(idx);
    emit dataChanged(mIdx, mIdx);
}

QVariantMap SensorModel::itemToMap(const SensorItem &s) const
{
    QVariantMap m;
    m.insert(QStringLiteral("id"), s.id);
    m.insert(QStringLiteral("shortName"), s.shortName);
    m.insert(QStringLiteral("fullName"), s.fullName);
    m.insert(QStringLiteral("description"), s.description);
    m.insert(QStringLiteral("enabled"), s.enabled);
    m.insert(QStringLiteral("isAcoustic"), s.isAcoustic);
    m.insert(QStringLiteral("operatingMode"), s.operatingMode);
    m.insert(QStringLiteral("modeOptions"), s.modeOptions);
    m.insert(QStringLiteral("maxRangeNM"), s.maxRangeNM);
    m.insert(QStringLiteral("frequencyBand"), s.frequencyBand);
    m.insert(QStringLiteral("bandOptions"), s.bandOptions);
    m.insert(QStringLiteral("gain"), s.gain);
    m.insert(QStringLiteral("sensitivity"), s.sensitivity);
    m.insert(QStringLiteral("updateIntervalMs"), s.updateIntervalMs);
    m.insert(QStringLiteral("prfHz"), s.prfHz);
    m.insert(QStringLiteral("sectorStartDeg"), s.sectorStartDeg);
    m.insert(QStringLiteral("sectorEndDeg"), s.sectorEndDeg);
    m.insert(QStringLiteral("health"), s.health);
    m.insert(QStringLiteral("commStatus"), s.commStatus);
    m.insert(QStringLiteral("protocol"), s.protocol);
    return m;
}
