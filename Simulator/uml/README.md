# Simulator UML Diagrams & Working Logic

This folder contains both PlantUML sources (`.puml`) and GitHub-compatible Mermaid diagrams documenting all C++/QML module boundaries, function connections, signal/slot flows, and simulation algorithms.

---

## 1. Component & Architecture Connections

Source: [architecture_components.puml](architecture_components.puml)

```mermaid
flowchart LR
    subgraph QML["QML UI Layer (Qt 5.12.12)"]
        Main["Main.qml"]
        TopBar["RangeScaleBar.qml"]
        PPI["PPIScope.qml"]
        Status["StatusBar.qml"]
        BotBar["ScopeControls.qml"]
        Panels["Right Rail Panels (Tracks / Sensors / Weapons / Config / Scenario / Signal)"]
        TgtDet["TargetDetails.qml"]
        Dialogs["OwnShipEditor.qml / ScenarioBuilder.qml"]
        SWPage["SensorsWeaponsPage.qml"]
    end

    subgraph Core["C++ Core Engine"]
        SimEng["SimulationEngine (20 Hz QTimer)"]
        Clock["SimulationClock"]
        Coord["CoordinateEngine"]
        Radar["RadarEngine"]
    end

    subgraph Models["C++ Data Models"]
        OwnMdl["OwnShipModel"]
        TrkMdl["TrackModel"]
        SnrMdl["SensorModel"]
        BrgMdl["BearingModel"]
        WpnMdl["WeaponModel"]
    end

    subgraph ConfigComm["Config, Network & Protocols"]
        Settings["SettingsManager (QSettings)"]
        ConfigMgr["ConfigurationManager (JSON)"]
        NetMgr["NetworkManager (UDP/TCP)"]
        ProtoMgr["ProtocolManager"]
        Parsers["AsterixParser / NmeaParser / BinaryMessageParser"]
    end

    Main --> TopBar
    Main --> PPI
    Main --> Status
    Main --> Panels
    Main --> BotBar
    Main --> Dialogs
    Main --> SWPage
    Panels --> TgtDet

    TopBar -->|stepRange| SimEng
    BotBar -->|overlays / northUp / Threat AI / Pause| SimEng
    PPI -->|selectTrack / selectBearing / selectOwnShip / clearSelection / hitTestBearing| SimEng
    TgtDet -->|toggleBallTab / interrogate / drop / setTrackBehavior| SimEng
    SWPage -->|applySensorConfig / applyWeaponConfig / reset| ConfigMgr

    SimEng --> Clock
    SimEng --> Radar
    SimEng --> Coord
    SimEng --> OwnMdl
    SimEng --> TrkMdl
    SimEng --> SnrMdl
    SimEng --> BrgMdl
    SimEng --> WpnMdl
    SimEng --> Settings
    SimEng --> ConfigMgr
    SimEng --> NetMgr
    SimEng --> ProtoMgr

    ConfigMgr --> SnrMdl
    ConfigMgr --> WpnMdl
    NetMgr -->|rawPacketReceived| ProtoMgr
    ProtoMgr --> Parsers
    ProtoMgr -->|upsertExternalTrack| TrkMdl
    ProtoMgr -->|setPosition / setCourse / setSpeed| OwnMdl
```

---

## 2. C++ Class & Signal/Slot Connections

Source: [class_diagram.puml](class_diagram.puml)

```mermaid
classDiagram
    class SimulationEngine {
        +setRangeByExp(exp)
        +stepRange(deltaExp)
        +toggleSimRunning()
        +toggleBallTab(trackId)
        +resetCenter()
        +selectTrack(trackId)
        +selectBearing(lobId)
        +selectOwnShip()
        +clearSelection()
        +hitTestBearing(dx, dy, radius)
        +setTrackBehavior(trackId, mode)
        +randomizeAllBehaviors()
        +scopeCenterOffsetPx(radius)
        +projectTrackPositionPx(idx, radius)
        +formatCursorBearingRange(dx, dy, radius)
        -onSimulationTick()
        -recomputeAllTrackGeometries(dt)
        -updateTrackBehaviorAI(track, ownLat, ownLon, dt)
    }

    class SimulationClock {
        +advance(realDt) double
        +setRunning(running)
        +setSpeedMultiplier(mult)
    }

    class CoordinateEngine {
        +latLonToBearingRange()
        +bearingRangeToLatLon()
        +advanceLatLon()
        +computeCpaTcpa()
        +bearingRangeToScreen()
        +screenToBearingRange()
    }

    class RadarEngine {
        +step(dt, targets, range)
        +evaluateDetectionQuality()
    }

    class TrackModel {
        +addTrack(item)
        +dropTrack(id)
        +interrogateTrack(id)
        +upsertExternalTrack(item)
        +getTrackAt(row)
    }

    class BearingModel {
        +addBearing()
        +removeBearingById(id)
        +recomputeIntersections()
    }

    class SensorModel {
        +toggleSensor(id)
        +validateAndApplyConfig(id, cfg)
        +resetDefaults(id)
    }

    class WeaponModel {
        +validateAndApplyConfig(id, cfg)
        +resetDefaults(id)
    }

    class ConfigurationManager {
        +saveScenarioJson()
        +loadScenarioJson()
        +deleteScenarioJson()
    }

    class NetworkManager {
        +startUdp(port)
        +startTcpServer(port)
        +connectTcpClient(host, port)
        +recordPacketProcessed(valid)
    }

    class ProtocolManager {
        +onRawPacketReceived(pkt, tag)
        +injectSyntheticPacket(proto)
        +injectMalformedTestPacket()
    }

    SimulationEngine *-- SimulationClock
    SimulationEngine *-- RadarEngine
    SimulationEngine *-- TrackModel
    SimulationEngine *-- BearingModel
    SimulationEngine *-- SensorModel
    SimulationEngine *-- WeaponModel
    SimulationEngine *-- ConfigurationManager
    SimulationEngine *-- NetworkManager
    SimulationEngine *-- ProtocolManager
    SimulationEngine ..> CoordinateEngine
    ConfigurationManager --> SensorModel
    ConfigurationManager --> WeaponModel
    ProtocolManager --> NetworkManager
    ProtocolManager --> TrackModel
```

---

## 3. Simulation Tick, Threat AI & Rendering Working Logic

Source: [simulation_tick_sequence.puml](simulation_tick_sequence.puml)

```mermaid
sequenceDiagram
    participant Timer as QTimer (50 ms)
    participant Sim as SimulationEngine
    participant Clock as SimulationClock
    participant Own as OwnShipModel
    participant Coord as CoordinateEngine
    participant Radar as RadarEngine
    participant QML as QML Scope & Panels

    Timer->>Sim: onSimulationTick()
    Sim->>Clock: advance(realDt)
    Clock-->>Sim: simDt = realDt * speedMultiplier
    Sim->>Own: advancePosition(simDt)
    Own->>Coord: advanceLatLon(lat, lon, crs, spd, simDt)
    loop Each TrackItem
        Sim->>Sim: updateTrackBehaviorAI(t, ownLat, ownLon, simDt)
        Sim->>Coord: advanceLatLon(t.lat, t.lon, t.crs, t.spd, simDt)
        Sim->>Coord: latLonToBearingRange(own, target)
        Sim->>Coord: computeCpaTcpa(...)
        Sim->>Radar: evaluateDetectionQuality(...)
    end
    Sim->>Radar: step(simDt, visibleCount, selectedRange)
    Radar-->>QML: diagnosticsUpdated()
    Sim-->>QML: frameUpdated() + behaviorChanged()
    QML->>Sim: projectTrackPositionPx() / scopeCenterOffsetPx()
```

---

## 4. Hooking State Machine & Protocol Ingestion

Source: [hooking_and_protocols_flow.puml](hooking_and_protocols_flow.puml)

```mermaid
stateDiagram-v2
    [*] --> TrackHooked : Initial load (TRK 0001)
    TrackHooked --> TrackHooked : Click TargetSymbol / Track Row / BRG_SNR Line
    TrackHooked --> BearingHooked : Click Manual LOB Line / Plotter Row
    TrackHooked --> OwnShipHooked : Click OwnShipMarker / Own Ship Card
    BearingHooked --> TrackHooked : Click TargetSymbol / Track Row
    BearingHooked --> OwnShipHooked : Click OwnShipMarker
    OwnShipHooked --> TrackHooked : Click TargetSymbol / Track Row
    OwnShipHooked --> BearingHooked : Click Manual LOB Line
    TrackHooked --> Unhooked : Double-Click (clearSelection)
    BearingHooked --> Unhooked : Double-Click (clearSelection)
    OwnShipHooked --> Unhooked : Double-Click (clearSelection)
    Unhooked --> TrackHooked : Click TargetSymbol / Track Row
    Unhooked --> BearingHooked : Click Manual LOB Line
    Unhooked --> OwnShipHooked : Click OwnShipMarker
```

### Function Connection Summary

| Trigger / Caller | Connected C++ Function | Side Effects & Signals Emitted |
| :--- | :--- | :--- |
| `RangeScaleBar` `−` / `+` or Scope `onWheel` | `SimulationEngine::stepRange(deltaExp)` | Clamps `rangeExp` (`-1..12`), sets `maxRangeNM = 2^exp`, persists via `SettingsManager`, emits `scopeConfigChanged()` & `frameUpdated()` |
| `PPIScope` `TargetSymbol.onClicked` | `SimulationEngine::selectTrack(id)` | Clears `ownShipSelected` & `selectedBearingId`, sets `selectedTrackId`, emits `selectionChanged()` |
| `PPIScope` `onClicked` (within 10px of LOB) | `SimulationEngine::hitTestBearing()` → `selectBearing(id)` / `selectTrack(id)` | Hooks closest ray (`TRACK` for `BRG_SNR`, `LOB` for manual `BearingModel`), emits `selectionChanged()` |
| `PPIScope` `OwnShipMarker.onClicked` | `SimulationEngine::selectOwnShip()` | Clears track & bearing hooks, sets `ownShipSelected = true`, emits `selectionChanged()` |
| Any item `onDoubleClicked` | `SimulationEngine::clearSelection()` | Clears all hooks, emits `selectionChanged()` |
| `TargetDetails` `Ball Tab` | `SimulationEngine::toggleBallTab(id)` | Sets `centeredTrackId`, shifts `scopeCenterOffsetPx()`, keeps cursor readout Own-Ship-relative |
| `ScopeControls` `Threat AI` | `SimulationEngine::setRandomBehaviorEnabled(bool)` | Enables/disables `updateTrackBehaviorAI()` across `AUTO` tracks, emits `behaviorChanged()` |
| `TargetDetails` `AI` buttons | `SimulationEngine::setTrackBehavior(id, mode)` | Assigns `AUTO` / `ATTACK` / `ESCAPE` / `ANOMALY` / `PATROL` / `MANUAL`, emits `behaviorChanged()` |
| `SensorsWeaponsPage` `Apply Changes` | `ConfigurationManager::applySensorConfig()` / `applyWeaponConfig()` | Validates ranges/intervals/protocols and updates `SensorModel` / `WeaponModel` |
| `NetworkManager::rawPacketReceived` | `ProtocolManager::onRawPacketReceived()` | Dispatches to `NmeaParser`, `BinaryMessageParser`, or `AsterixParser`; updates `TrackModel` / `OwnShipModel` or increments `droppedPacketCount` |
