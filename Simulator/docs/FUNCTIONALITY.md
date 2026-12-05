# Simulator — Functional & Working Logic Reference

## 1. Application Bootstrap & Ownership

`main.cpp` initializes `QGuiApplication` with `Fusion` style, instantiates a single `SimulationEngine` instance as the C++ source of truth, and exposes its models and controllers to QML via `QQmlContext::setContextProperty`:

| Context Property | C++ Class | Responsibility |
| :--- | :--- | :--- |
| `simEngine` | `SimulationEngine` | 20 Hz tick loop, Threat AI, Ball Tab, projection helpers, scenario orchestration |
| `simClock` | `SimulationClock` | UTC simulation time, speed multiplier (`0.25x`–`32x`), pause/resume |
| `radarEngine` | `RadarEngine` | Simulated RF/acoustic waveform buffers, SNR, clutter, noise floor, detection quality |
| `ownShipModel` | `OwnShipModel` | Own Ship hull name, geodetic lat/lon, course, speed, heading, draft/depth |
| `trackModel` | `TrackModel` | `QAbstractListModel` of tactical tracks, trails, selection, IFF interrogation |
| `sensorModel` | `SensorModel` | `QAbstractListModel` of 7 sensor channels, parameters, health, comm status |
| `bearingModel` | `BearingModel` | `QAbstractListModel` of `AN/BRD-7` Lines of Bearing (LOB) and cross-fixes |
| `weaponModel` | `WeaponModel` | `QAbstractListModel` of 5 non-operational simulated launcher configurations |
| `settingsManager` | `SettingsManager` | `QSettings` persistence (Dark/Light theme, range exponent, overlay switches) |
| `configManager` | `ConfigurationManager` | Sensor/Weapon validation and JSON scenario file persistence |
| `networkManager` | `NetworkManager` | Non-blocking `QUdpSocket`, `QTcpServer`, `QTcpSocket`, RX/drop counters |
| `protocolManager` | `ProtocolManager` | Protocol routing (`ASTERIX`, `NMEA`, `BINARY`), synthetic test packet TX/RX |

---

## 2. Coordinate & Kinematic Pipeline (`CoordinateEngine`)

All target positions are stored as geodetic coordinates (`latitude`, `longitude`) rather than fixed screen pixels:

1. **Advancement**: On each tick (`simDtSeconds = realDt * speedMultiplier`), `OwnShipModel::advancePosition()` and `TrackModel` items advance along great-circle arcs via `CoordinateEngine::advanceLatLon()`.
2. **Relative Geometry**: `CoordinateEngine::latLonToBearingRange()` computes true bearing (`0°–359.9°`) and nautical-mile distance (`EarthRadiusNM = 3440.065`) from Own Ship to every track.
3. **CPA / TCPA**: `CoordinateEngine::computeCpaTcpa()` solves the relative velocity vector in the local tangent plane (East/North NM/hr) to compute Closest Point of Approach (NM) and Time to CPA (minutes, or `--` if diverging).
4. **Screen Projection**: `CoordinateEngine::bearingRangeToScreen()` maps `(bearing, range)` onto `(dx, dy)` inside `scopeRadiusPx` using `maxRangeNM` and orientation (`northUp ? 0 : -ownCourse`).

---

## 3. PPI Scope, Symbology & Hooking (`PPIScope.qml`)

### Scope Visualization
- **Range Scale (`RangeScaleBar.qml`)**: Minimal top-center `[ − | 64 NM | + ]` stepper adjusting `rangeExp` from `-1` (`0.5 NM`) to `12` (`4096 NM`) in powers of two, also controllable via mouse wheel on the scope or stepper.
- **Azimuth Dial & Rings (`PPIScope.qml`, `RangeRings.qml`)**: 360° dial ticks (1°, 5°, 10°, 30°), cardinal labels (`N 000°`, `E 090°`, `S 180°`, `W 270°`), Own Ship outer-rim course arrow, optional 4-step range rings, and 30° radial grid lines.
- **Tactical Icons (`TargetSymbol.qml`, `OwnShipMarker.qml`)**:
  - `AIR`: Pointed shield badge with fighter cutout (`HST` red `#F87171`, `FRD` blue `#60A5FA`, `UNK` amber `#FBBF24`, `NEU` green `#34D399`).
  - `SRF`: Solid diamond badge with ship silhouette cutout.
  - `SUB`: Inverted shield badge with submarine silhouette cutout.
  - `Own Ship`: Concentric cyan beacon with course-aligned bow tick.
  - `Hooked Reticle`: Four corner brackets drawn around the hooked track or Own Ship.
- **Velocity Vectors (`TargetVector.qml`)**: Anchored with `TargetSymbol` at the exact same projected coordinate item and scaled reactively via `simEngine.targetScaleFactor`.

### Multi-Entity Hooking & Ball Tab
- **Tracks**: Click a target on the PPI or a row in `TracksPanel` → `simEngine.selectTrack(trackId)`.
- **Bearings (LOBs)**: Click any plotted LOB or `BRG_SNR` track bearing line within `10 px` (`SimulationEngine::hitTestBearing`) or a row in `SensorsPanel` → hooks the track (`BRG_SNR`) or manual LOB (`simEngine.selectBearing`).
- **Own Ship**: Click Own Ship on the PPI or the top-left Own Ship card (`StatusBar.qml`) → `simEngine.selectOwnShip()`, showing live Own Ship telemetry in `TargetDetails.qml`.
- **Double-Click Unhook**: Double-clicking a target, Own Ship, bearing line, or track row invokes `simEngine.clearSelection()`.
- **Ball Tab**: Clicking `Ball Tab` in `TargetDetails.qml` sets `centeredTrackId`, computing `scopeCenterOffsetPx()` to center the hooked target while shifting Own Ship, bearing lines, trails, and all other contacts proportionally. Cursor bearing/range (`formatCursorBearingRange`) remains Own-Ship-relative at all times.

---

## 4. Threat AI & Random Behavior (`SimulationEngine::updateTrackBehaviorAI`)

When **Threat AI** (`randomBehaviorEnabled`) is enabled from the bottom bar (`ScopeControls.qml`) or `ScenarioPanel.qml`, or when an individual target's AI mode is overridden in `TargetDetails.qml` (`AUTO`, `ATK`, `ESC`, `ANM`, `PAT`, `MAN`), targets execute smooth kinematic maneuvers limited by category turn rates (`AIR: 10°/s`, `SUB: 3.5°/s`, `SRF: 2.5°/s`):

- **`ATTACK` (`INTERCEPT`)**: Steers onto a lead-pursuit bearing toward Own Ship at `1.22×` base speed; executes a `125°` break-away weave if closing inside `3.5 NM`.
- **`ESCAPE` (`EVADE`)**: Steers away from Own Ship (`bearingToOwn + 180° ± 35°` jink) and accelerates up to `1.32×` base speed inside `40 NM`.
- **`ANOMALY` (`ZIG-ZAG` / `SURGE` / `EMCON`)**: Randomly cycles every `6–15 s` between sharp `65°–150°` heading reversals, high-speed `1.45×` surges toward Own Ship, or `4–8 s` simulated `EMCON` coasting (reduced detection quality & `COASTING` status).
- **`PATROL`**: Steady transit with gentle `±20°` heading variations every `18–36 s`.
- **`AUTO`**: Dynamically assigns and periodically transitions strategies weighted by track allegiance (`HST`, `UNK`, `NEU`, `FRD`).

---

## 5. Sensors, Bearing Plotter & Simulated Weapons

- **7 Sensor Channels (`SensorModel`)**:
  1. `AIR_RDR` (`AN/SPY-1D`)
  2. `SURF_RDR` (`AN/SPS-67`)
  3. `HULL_SNR` (`AN/SQS-53C`)
  4. `TOWED_SNR` (`AN/SQR-19`)
  5. `ESM` (`AN/SLQ-32`)
  6. `LINK16` (`AIS / Link 16`)
  7. `BRG_SNR` (`AN/BRD-7 — Bearing / DF Sensor`)
- **Sensor Visibility & Ageing**: Disabling a sensor channel hides/marks its tracks `OFFLINE`. Targets exceeding sensor `maxRangeNM` transition from `TRACKING` → `COASTING` → `LOST` (`> 18 s`) and reacquire when back inside range.
- **Bearing Plotter (`BearingModel`)**: Plots custom LOBs from Own Ship's lat/lon at creation time and automatically computes forward ray triangulation intersections (`FIX LOB-xx/LOB-yy`) when Own Ship moves between LOB plots.
- **Simulated Weapons Bay (`WeaponModel`, `WeaponsPanel.qml`)**: Displays non-operational simulated status and configuration fields (`Mk 41 VLS`, `RGM-84 Harpoon`, `Mk 45 5"/62 Naval Gun`, `Mk 32 Torpedo`, `Phalanx CIWS`).
- **Full-Page Configurator (`SensorsWeaponsPage.qml`)**: `20%` sidebar / `80%` validated parameter editor (`ConfigurationManager`) with `Apply Changes` and `Reset Defaults`.

---

## 6. Scenarios & Own Ship Editor

- **`OwnShipEditor.qml`**: Validates vessel name, decimal or DDM latitude/longitude (`36°48.4'N`, `075°58.2'W`), course, speed (`0–80 KT`), heading, draft/depth, and UTC time (`HH:MM:SSZ`).
- **`ScenarioPanel.qml` & `ScenarioBuilder.qml`**: Supports quick contact injection, training presets (`Littoral Surface & Air`, `ASW Subsurface Ambush`, `Strait Intercept Alpha`), multi-track drafting/editing with behavior modes, and JSON persistence via `ConfigurationManager` (stored under `AppDataLocation/scenarios` with writable fallbacks).

---

## 7. Communication & Protocol Adapters

- **`AsterixParser`**: Implements EUROCONTROL ASTERIX CAT 048 block header (`CAT + 16-bit BE length`), extensible `FSPEC`, `I048/010` (SAC/SIC), `I048/140` (Time of Day `1/128 s`), `I048/020` (TRD), `I048/040` (Polar `RHO 1/256 NM`, `THETA 360/65536°`), `I048/161` (Track Number), and `I048/200` (Polar Velocity `2^-14 NM/s`, `360/65536°`).
- **`NmeaParser`**: Parses and encodes `$RATTM` and `$GPRMC` sentences with `$` framing and `*XX` XOR checksum validation.
- **`BinaryMessageParser`**: Parses and encodes a documented 36-byte big-endian simulation frame (`0xAE51` magic, version `1`, track/category/allegiance/polar/kinematic fields, CRC-16/CCITT).
- **`NetworkManager` & `ProtocolManager`**: Non-blocking UDP listener/sender and TCP server/client sockets; malformed packets increment `droppedPacketCount` and log diagnostics in `SignalPanel.qml`.
