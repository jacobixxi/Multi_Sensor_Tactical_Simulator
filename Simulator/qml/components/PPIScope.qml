import QtQuick 2.12
import "../styles"

Item {
    id: root

    readonly property real scopeRadius: Math.max(120, Math.min(width, height) * 0.5 - 23)
    readonly property real centerX: width * 0.5
    readonly property real centerY: height * 0.5

    property string hoveredBearingKey: ""
    property string cursorReadout: "---° / --.- NM"

    readonly property int rev: simEngine.simRevision
    readonly property point centerOff: {
        var r = rev
        return simEngine.scopeCenterOffsetPx(scopeRadius)
    }

    function pad3(n) {
        var s = String(Math.round(n) % 360)
        while (s.length < 3) s = "0" + s
        return s
    }

    function repaintDynamicCanvases() {
        trailCanvas.requestPaint()
        ownArrowCanvas.requestPaint()
    }

    onWidthChanged: {
        dialCanvas.requestPaint()
        repaintDynamicCanvases()
    }
    onHeightChanged: {
        dialCanvas.requestPaint()
        repaintDynamicCanvases()
    }

    Connections {
        target: simEngine
        onFrameUpdated: root.repaintDynamicCanvases()
        onScopeConfigChanged: {
            dialCanvas.requestPaint()
            root.repaintDynamicCanvases()
        }
    }

    Connections {
        target: Theme
        onDarkModeChanged: {
            dialCanvas.requestPaint()
            root.repaintDynamicCanvases()
        }
    }

    // Outer 360-degree dial disc, bezel halo, phosphor radial shading, ticks & labels
    Canvas {
        id: dialCanvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)

            var cx = root.centerX
            var cy = root.centerY
            var rOuter = root.scopeRadius

            ctx.save()

            // 1. Subtle outer halo separating the circular scope from the bay background
            var halo = ctx.createRadialGradient(cx, cy, rOuter - 2, cx, cy, rOuter + 16)
            halo.addColorStop(0.0, "rgba(92, 198, 186, 0.24)")
            halo.addColorStop(0.45, "rgba(26, 53, 80, 0.16)")
            halo.addColorStop(1.0, "rgba(2, 10, 20, 0.0)")
            ctx.fillStyle = halo
            ctx.beginPath()
            ctx.arc(cx, cy, rOuter + 16, 0, Math.PI * 2)
            ctx.fill()

            // 2. Clean flat dark navy scope interior (distinct from darker bay)
            ctx.fillStyle = Theme.scopeBackground
            ctx.beginPath()
            ctx.arc(cx, cy, rOuter, 0, Math.PI * 2)
            ctx.fill()

            // 3. Recessed azimuth dial track ring (outermost 17px band)
            ctx.save()
            ctx.strokeStyle = "rgba(2, 10, 20, 0.45)"
            ctx.lineWidth = 17
            ctx.beginPath()
            ctx.arc(cx, cy, rOuter - 8.5, 0, Math.PI * 2)
            ctx.stroke()
            ctx.restore()

            // Inner hairline of the azimuth track
            ctx.strokeStyle = "rgba(92, 198, 186, 0.28)"
            ctx.lineWidth = 1
            ctx.beginPath()
            ctx.arc(cx, cy, rOuter - 17, 0, Math.PI * 2)
            ctx.stroke()

            // 4. Outer chamfered tactical bezel rim
            ctx.strokeStyle = Theme.scopeBezelOuter
            ctx.lineWidth = 4
            ctx.beginPath()
            ctx.arc(cx, cy, rOuter + 1.5, 0, Math.PI * 2)
            ctx.stroke()

            ctx.strokeStyle = Theme.scopeDiscBorder
            ctx.lineWidth = 1.6
            ctx.beginPath()
            ctx.arc(cx, cy, rOuter, 0, Math.PI * 2)
            ctx.stroke()

            // 5. 360-degree ticks & azimuth labels
            var brgOffset = simEngine.northUp ? 0.0 : -ownShipModel.course
            for (var deg = 0; deg < 360; deg += 1) {
                var rad = (deg - 90.0) * Math.PI / 180.0
                var isMajor = (deg % 30 === 0)
                var isTen = (deg % 10 === 0)
                var isFive = (deg % 5 === 0)
                var isCardinal = (deg % 90 === 0)
                var rInner = isMajor ? (rOuter - 16) : (isTen ? (rOuter - 13) : (isFive ? (rOuter - 9) : (rOuter - 5)))

                ctx.strokeStyle = isCardinal ? Theme.scopePrimary : ((isMajor || isTen || isFive) ? Theme.scopeTickMajor : Theme.scopeTickMinor)
                ctx.globalAlpha = isCardinal ? 1.0 : ((isMajor || isTen || isFive) ? 0.85 : 0.40)
                ctx.lineWidth = isCardinal ? 1.8 : (isMajor ? 1.5 : (isTen ? 1.2 : (isFive ? 1.0 : 0.7)))

                ctx.beginPath()
                ctx.moveTo(cx + Math.cos(rad) * rInner, cy + Math.sin(rad) * rInner)
                ctx.lineTo(cx + Math.cos(rad) * rOuter, cy + Math.sin(rad) * rOuter)
                ctx.stroke()

                if (isTen) {
                    var labelDeg = Math.round(((deg - brgOffset) % 360 + 360) % 360) % 360
                    var txt = root.pad3(labelDeg) + "°"
                    if (simEngine.northUp) {
                        if (deg === 0) txt = "N 000°"
                        else if (deg === 90) txt = "E 090°"
                        else if (deg === 180) txt = "S 180°"
                        else if (deg === 270) txt = "W 270°"
                    }
                    var rText = rOuter + 15
                    ctx.globalAlpha = isCardinal ? 1.0 : (isMajor ? 0.92 : 0.68)
                    ctx.fillStyle = (simEngine.northUp && isCardinal) ? Theme.scopePrimary : (isMajor ? Theme.scopeTickMajor : Theme.scopeTickMinor)
                    ctx.font = (isMajor || isCardinal) ? "bold 10px monospace" : "9px monospace"
                    ctx.textAlign = "center"
                    ctx.textBaseline = "middle"
                    ctx.fillText(txt, cx + Math.cos(rad) * rText, cy + Math.sin(rad) * rText)
                }
            }
            ctx.restore()
        }
    }

    // Interior scope contents (clipped via Canvas clip() and radial bounds — no ShaderEffect dependency)
    Item {
        id: scopeInterior
        anchors.fill: parent

        // Concentric Range Rings & Radial Grid
        RangeRings {
            anchors.fill: parent
            scopeRadius: root.scopeRadius
            maxRangeNM: simEngine.maxRangeNM
            showRings: simEngine.showRings
            showGrid: simEngine.showGrid
        }

        // Target History Trails Canvas
        Canvas {
            id: trailCanvas
            anchors.fill: parent
            onPaint: {
                var ctx = getContext("2d")
                ctx.clearRect(0, 0, width, height)

                var cnt = trackModel.count
                ctx.save()
                ctx.beginPath()
                ctx.arc(root.centerX, root.centerY, root.scopeRadius - 1, 0, Math.PI * 2)
                ctx.clip()
                for (var i = 0; i < cnt; ++i) {
                    var trk = trackModel.getTrackAt(i)
                    if (!trk || !trk.isVisible)
                        continue
                    var all = trk.allegiance
                    var pts = simEngine.projectTrackTrailPx(i, root.scopeRadius)
                    if (!pts || pts.length < 2)
                        continue

                    ctx.fillStyle = Theme.scopeAllegianceColor(all)
                    for (var p = 0; p < pts.length; ++p) {
                        ctx.globalAlpha = 0.15 + 0.45 * (p / pts.length)
                        ctx.beginPath()
                        ctx.arc(root.centerX + pts[p].x, root.centerY + pts[p].y, 1.5, 0, Math.PI * 2)
                        ctx.fill()
                    }
                }
                ctx.restore()
            }
        }

        // Manual Bearing Lines (AN/BRD-7) — always originate from Own Ship
        Repeater {
            model: simEngine.showBearings && sensorModel.isSensorEnabled("BRG_SNR") ? bearingModel : null
            delegate: BearingLine {
                width: scopeInterior.width
                height: scopeInterior.height
                originX: root.centerX + root.centerOff.x
                originY: root.centerY + root.centerOff.y
                centerX: root.centerX
                centerY: root.centerY
                scopeRadius: root.scopeRadius
                bearingDeg: model.bearingDeg
                ownCourse: ownShipModel.course
                northUp: simEngine.northUp
                allegiance: model.allegiance
                customColorHex: model.colorHex
                labelText: model.label
                showLabel: simEngine.showLabels
                selected: model.lobId === bearingModel.selectedBearingId
                hovered: root.hoveredBearingKey === ("LOB:" + model.lobId)
            }
        }

        // Bearing Sensor (BRG_SNR) Tracks Rendered as LOBs
        Repeater {
            model: simEngine.showBearings && sensorModel.isSensorEnabled("BRG_SNR") ? trackModel : null
            delegate: BearingLine {
                visible: model.sensorId === "BRG_SNR" && model.isVisible
                width: scopeInterior.width
                height: scopeInterior.height
                originX: root.centerX + root.centerOff.x
                originY: root.centerY + root.centerOff.y
                centerX: root.centerX
                centerY: root.centerY
                scopeRadius: root.scopeRadius
                bearingDeg: model.bearing
                ownCourse: ownShipModel.course
                northUp: simEngine.northUp
                allegiance: model.allegiance
                labelText: model.trackId + " " + root.pad3(model.bearing) + "°"
                showLabel: simEngine.showLabels
                selected: model.trackId === trackModel.selectedTrackId
                hovered: root.hoveredBearingKey === ("TRACK:" + model.trackId)
            }
        }

        // Scope Background MouseArea (handles Bearing Line hover/hook, cursor readout, & wheel zoom; sits below TargetSymbol & OwnShipMarker)
        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.LeftButton
            cursorShape: root.hoveredBearingKey.length > 0 ? Qt.PointingHandCursor : Qt.CrossCursor

            onPositionChanged: {
                var dx = mouse.x - root.centerX
                var dy = mouse.y - root.centerY
                if (Math.sqrt(dx * dx + dy * dy) <= root.scopeRadius) {
                    root.cursorReadout = simEngine.formatCursorBearingRange(dx, dy, root.scopeRadius)
                    var hit = simEngine.hitTestBearing(dx, dy, root.scopeRadius)
                    root.hoveredBearingKey = (hit && hit.id) ? (hit.kind + ":" + hit.id) : ""
                } else {
                    root.hoveredBearingKey = ""
                }
            }
            onExited: {
                root.cursorReadout = "---° / --.- NM"
                root.hoveredBearingKey = ""
            }
            onClicked: {
                var dx = mouse.x - root.centerX
                var dy = mouse.y - root.centerY
                if (Math.sqrt(dx * dx + dy * dy) <= root.scopeRadius) {
                    var hit = simEngine.hitTestBearing(dx, dy, root.scopeRadius)
                    if (hit && hit.kind === "TRACK") {
                        simEngine.selectTrack(hit.id)
                    } else if (hit && hit.kind === "LOB") {
                        simEngine.selectBearing(hit.id)
                    }
                }
            }
            onDoubleClicked: {
                simEngine.clearSelection()
            }
            onWheel: {
                simEngine.stepRange(wheel.angleDelta.y > 0 ? -1 : 1)
            }
        }

        // Bearing Triangulation Intersection Fixes
        Repeater {
            model: simEngine.showBearings && sensorModel.isSensorEnabled("BRG_SNR") ? bearingModel.intersections : []
            delegate: Item {
                readonly property point fixPx: {
                    var r = root.rev
                    return simEngine.projectLatLonPx(modelData.latitude, modelData.longitude, root.scopeRadius)
                }
                x: root.centerX + fixPx.x - 10
                y: root.centerY + fixPx.y - 10
                width: 20
                height: 20
                Rectangle {
                    anchors.centerIn: parent
                    width: 10
                    height: 10
                    color: "transparent"
                    border.color: Theme.scopeUnknown
                    border.width: 1.5
                    rotation: 45
                }
                Text {
                    visible: simEngine.showLabels
                    anchors.top: parent.bottom
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: modelData.label
                    color: Theme.scopeUnknown
                    font.family: StyleConstants.fontMono
                    font.pixelSize: 9
                }
            }
        }

        // Own Ship Marker (click to hook Own Ship details; double-click to unhook)
        OwnShipMarker {
            x: root.centerX + root.centerOff.x - width * 0.5
            y: root.centerY + root.centerOff.y - height * 0.5
            visible: Math.sqrt(root.centerOff.x * root.centerOff.x + root.centerOff.y * root.centerOff.y) <= root.scopeRadius - 4
            selected: simEngine.ownShipSelected
            courseDeg: ownShipModel.course
            northUp: simEngine.northUp
            onClicked: simEngine.selectOwnShip()
            onDoubleClicked: simEngine.clearSelection()
        }

        // Target Velocity Vectors & Symbols (anchored to exact same track origin so zoom never misaligns)
        Repeater {
            model: trackModel
            delegate: Item {
                readonly property point posPx: {
                    var r = root.rev
                    var e = simEngine.rangeExp
                    return simEngine.projectTrackPositionPx(index, root.scopeRadius)
                }
                x: root.centerX + posPx.x
                y: root.centerY + posPx.y
                width: 0
                height: 0
                visible: model.isVisible && Math.sqrt(posPx.x * posPx.x + posPx.y * posPx.y) <= root.scopeRadius - 4

                TargetVector {
                    anchors.centerIn: parent
                    visibleFlag: model.isVisible && simEngine.showVectors
                    courseDeg: model.course
                    speedKnots: model.speed
                    ownCourse: ownShipModel.course
                    northUp: simEngine.northUp
                    targetScale: simEngine.targetScaleFactor
                    vectorColor: Theme.scopeAllegianceColor(model.allegiance)
                }

                TargetSymbol {
                    anchors.centerIn: parent
                    trackId: model.trackId
                    category: model.category
                    allegiance: model.allegiance
                    status: model.status
                    courseDeg: model.course
                    ownCourse: ownShipModel.course
                    northUp: simEngine.northUp
                    selected: model.trackId === trackModel.selectedTrackId
                    showLabel: simEngine.showLabels
                    targetScale: simEngine.targetScaleFactor
                    onClicked: simEngine.selectTrack(model.trackId)
                    onDoubleClicked: simEngine.clearSelection()
                }
            }
        }
    }

    // Own Ship Outer Dial Course Arrow (rotates on dial rim; never clipped)
    Canvas {
        id: ownArrowCanvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)
            var cx = root.centerX
            var cy = root.centerY
            var r = root.scopeRadius
            var dialDeg = simEngine.northUp ? ownShipModel.course : 0.0

            ctx.save()
            ctx.translate(cx, cy)
            ctx.rotate(dialDeg * Math.PI / 180.0)
            ctx.fillStyle = Theme.scopePrimary
            ctx.strokeStyle = Theme.scopeBackground
            ctx.lineWidth = 1
            ctx.beginPath()
            ctx.moveTo(0, -r)
            ctx.lineTo(-7, -r + 16)
            ctx.lineTo(0, -r + 11)
            ctx.lineTo(7, -r + 16)
            ctx.closePath()
            ctx.fill()
            ctx.stroke()
            ctx.restore()
        }
    }
}
