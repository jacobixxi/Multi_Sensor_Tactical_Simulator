# Simulator — Multi-Sensor Tactical Radar Workstation

Native desktop tactical Plan Position Indicator (PPI) simulator implemented in **C++14** and **Qt Quick / QML** using **Qt 5.12.12-compatible APIs** (`QtQuick 2.12`, `QtQuick.Controls 2.5`, `QtQuick.Layouts 1.12`, `QtQuick.Window 2.12`).

## Key Capabilities

- **360° Tactical PPI Scope**: True geodetic (`lat`/`lon`) → relative bearing/range → screen projection, `North-Up` / `Head-Up` orientation, `2^n` range scale (`0.5 NM` to `4096 NM`), zoom-responsive scaling, historical trails, and overlay switches (`Labels`, `Vectors`, `Bearings`, `Rings`, `Grid`).
- **Tactical Target Icons**: Solid-badge vector symbols with internal silhouette cutouts for `AIR`, `SRF`, and `SUB` across `HOSTILE`, `FRIENDLY`, `UNKNOWN`, and `NEUTRAL` allegiances, plus corner-bracket hook reticles and Own Ship concentric beacon.
- **Multi-Entity Hooking & Ball Tab**: Click to hook Tracks, Bearing Lines (LOBs), or Own Ship; double-click to unhook; Ball Tab off-centers the scope onto any hooked track while keeping cursor bearing/range relative to Own Ship.
- **Threat AI & Random Behavior**: Per-target and global tactical AI supporting `AUTO`, `ATTACK` (`INTERCEPT`), `ESCAPE` (`EVADE`), `ANOMALY` (`ZIG-ZAG` / `SURGE` / `EMCON`), `PATROL`, and `MANUAL` modes with category-realistic turn rates and speed ramping.
- **7 Simulated Sensor Channels & AN/BRD-7 Bearing Plotter**: Air Radar, Surface Radar, Hull Sonar, Towed Sonar, ESM / Passive, AIS / Link 16, and Bearing Sensor (`AN/BRD-7`) with LOB plotting and multi-origin triangulation fixes.
- **Simulated Weapons Bay & Full-Page Configurator**: 5 non-operational simulated launcher configurations and a `20:80` split full-page configuration view (`SensorsWeaponsPage.qml`) with validation and default reset.
- **Modular Protocol & Network Layer**: Non-blocking `QUdpSocket` / `QTcpServer` / `QTcpSocket` transport with separate `AsterixParser` (CAT 048), `NmeaParser` (`$RATTM` / `$GPRMC`), and `BinaryMessageParser` (`0xAE51` + CRC-16/CCITT) adapters.
- **Light & Dark Themes**: Persisted via `QSettings`, keeping the radar scope dark navy in both themes.

## Prerequisites & Build (Ubuntu Linux)

Requires Qt 5.12.12+ development packages (`qtbase5-dev`, `qtdeclarative5-dev`, `qtquickcontrols2-5-dev`) and `g++`:

```bash
mkdir -p build && cd build
qmake ../Simulator.pro
make -j$(nproc)
./Simulator
```

## Documentation Index

- [Functional Documentation](docs/FUNCTIONALITY.md)
- [UML Architecture, Class & Sequence Diagrams](uml/README.md)
