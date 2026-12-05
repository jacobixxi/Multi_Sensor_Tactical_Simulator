# Multi-Sensor Tactical PPI Simulator

Native Qt Quick / QML + C++ desktop tactical surveillance and radar/sonar simulation workstation (`Simulator`), compatible with **Qt 5.12.12** on Linux Ubuntu.

## Repository Structure

```text
Sim/
├── .gitignore
├── README.md
├── Design/                               # Original HTML/SVG UI & icon specifications
│   ├── aegis_ppi_implementation_handoff_prompt.md
│   ├── aegis_ppi_multi_sensor_tactical_simulator.html
│   └── icons/aegis_ppi_tactical_target_icon_set.html
└── Simulator/                            # Qt 5.12.12 / C++ / QML Application
    ├── Simulator.pro                     # qmake build configuration
    ├── qml.qrc                           # Embedded QML & example scenarios
    ├── main.cpp                          # Application bootstrap & QML context wiring
    ├── README.md                         # Build, run & architecture quickstart
    ├── docs/FUNCTIONALITY.md             # Detailed feature & module guide
    ├── uml/                              # Architecture, Class, Sequence & Flow UMLs
    ├── core/                             # SimulationEngine, Clock, Coordinate & Radar engines
    ├── models/                           # QAbstractListModel & OwnShip state models
    ├── configuration/                    # SettingsManager (QSettings) & JSON scenarios
    ├── protocols/                        # ASTERIX CAT 048, NMEA-0183, Custom Binary parsers
    ├── communications/                   # Non-blocking UDP/TCP transport & ProtocolManager
    ├── qml/                              # QML views, PPI scope, panels, dialogs, styles
    └── scenarios/                        # Bundled JSON training scenarios
```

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
