# Multi-Sensor Tactical PPI Simulator

Native Qt Quick / QML + C++ desktop tactical surveillance and radar/sonar simulation workstation (`Simulator`), compatible with **Qt 5.12.12** on Linux Ubuntu.

## Repository Structure

```text
Sim/
├── .gitignore
├── README.md
└── Simulator/                            # Qt 5.12.12 / C++ / QML Application
    ├── Simulator.pro                     # qmake build configuration
    ├── qml.qrc                           # Embedded QML & example scenarios
    ├── main.cpp                          # Application bootstrap & QML context wiring
    ├── README.md                         # Build, run & architecture quickstart
    ├── docs/
    │   ├── FUNCTIONALITY.md              # Detailed feature & module guide
    │   └── images/                       # UI screenshots for repository showcase
    ├── uml/                              # Architecture, Class, Sequence & Flow UMLs
    ├── core/                             # SimulationEngine, Clock, Coordinate & Radar engines
    ├── models/                           # QAbstractListModel & OwnShip state models
    ├── configuration/                    # SettingsManager (QSettings) & JSON scenarios
    ├── protocols/                        # ASTERIX CAT 048, NMEA-0183, Custom Binary parsers
    ├── communications/                   # Non-blocking UDP/TCP transport & ProtocolManager
    ├── qml/                              # QML views, PPI scope, panels, dialogs, styles
    └── scenarios/                        # Bundled JSON training scenarios
```

## UI Showcase & Screenshots

### 1. Tactical PPI Scope (Dark Mode) & Track Hooking
360° tactical Plan Position Indicator showing geodetic-projected Air/Surface/Subsurface target symbols (`HOSTILE`, `FRIENDLY`, `UNKNOWN`, `NEUTRAL`), corner-bracket hook reticle on `TRK 0001`, and bearing LOB overlays.

![Tactical PPI Scope - Dark Mode](Simulator/docs/images/01_tactical_ppi_dark.png)

### 2. Ball Tab Off-Center Tracking & Autonomous Threat AI
Off-center **Ball Tab** lock on `TRK 0002` with **Threat AI** active (`EMCON` tactical mode), range rings, and polar/cartesian grid overlays.

![Ball Tab & Threat AI](Simulator/docs/images/02_ball_tab_threat_ai.png)

### 3. Multi-Sensor Channels & AN/BRD-7 Bearing Plotter
7 simulated sensor channels (Air Radar, Surface Radar, Hull Sonar, Towed Sonar, ESM/Passive, AIS/Link 16, and Bearing/DF Sensor) paired with interactive LOB plotting and triangulation fixes.

![Sensors & Bearing Plotter](Simulator/docs/images/03_sensors_bearing_plotter.png)

### 4. RF/Acoustic Signal Diagnostics & Live Protocol Adapters
Simulated A-Scope echo return, passive sonar spectrum, and live UDP/TCP ingestion logs decoding **ASTERIX CAT 048** and **NMEA-0183** packets into tactical tracks.

![Signal & Protocol Adapters](Simulator/docs/images/04_signal_protocols_asterix_nmea.png)

### 5. Scenario Builder & Track Configurator Modal
Interactive scenario editor allowing runtime track injection, kinematics editing, and per-track AI behavior assignment.

![Scenario Builder Modal](Simulator/docs/images/05_scenario_builder_modal.png)

### 6. Full-Page 20:80 Sensors & Weapons Configurator
Dedicated split-pane configuration view for detailed parameter editing across simulated sensor channels (e.g., `AN/BRD-7`) and launcher systems (`Mk 41 VLS`, `RGM-84`, `Mk 45`, `Mk 32`, `Phalanx CIWS`).

![Sensors & Weapons Configurator](Simulator/docs/images/06_sensors_weapons_configurator.png)

### 7. Light Mode UI (High-Contrast Dark Navy PPI Scope)
Persisted theme switching where surrounding panels transition to a light palette while preserving a high-contrast dark navy radar display.

![Tactical PPI Scope - Light Mode](Simulator/docs/images/07_tactical_ppi_light_mode.png)

## Quick Build & Run

```bash
cd Simulator
mkdir -p build && cd build
qmake ../Simulator.pro
make -j$(nproc)
./Simulator
```

## Documentation & UML

- [Simulator Overview & Build Guide](Simulator/README.md)
- [Functional & Operational Documentation](Simulator/docs/FUNCTIONALITY.md)
- [UML Diagrams & Working Logic](Simulator/uml/README.md)
