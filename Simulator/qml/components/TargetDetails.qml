import QtQuick 2.12
import QtQuick.Layouts 1.12
import "../styles"

Rectangle {
    id: root
    color: Theme.surface
    border.width: 1
    border.color: Theme.border
    radius: StyleConstants.radiusMd
    implicitHeight: col.implicitHeight + 20

    signal editOwnShipRequested()

    readonly property var trk: trackModel.selectedTrack
    readonly property var brg: bearingModel.selectedBearing
    readonly property bool hasOwnShip: simEngine.ownShipSelected
    readonly property bool hasTrack: !hasOwnShip && trk && trk.trackId !== undefined
    readonly property bool hasBearing: !hasOwnShip && !hasTrack && brg && brg.lobId !== undefined
    readonly property string activeAll: hasOwnShip ? "FRD" : (hasTrack ? trk.allegiance : (hasBearing ? brg.allegiance : "UNK"))
    readonly property color allColor: hasOwnShip ? Theme.primary : Theme.allegianceColor(activeAll)
    readonly property bool isCentered: hasTrack && simEngine.centeredTrackId === trk.trackId
    readonly property bool isOwnCentered: simEngine.centeredTrackId === ""

    function pad3(n) {
        var s = String(Math.round(n) % 360)
        while (s.length < 3) s = "0" + s
        return s
    }

    ColumnLayout {
        id: col
        anchors.fill: parent
        anchors.margins: 10
        spacing: 8

        // Header Row
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Text {
                text: root.hasOwnShip ? "OWN SHIP DETAILS" : (root.hasBearing ? "BEARING DETAILS" : "TARGET DETAILS")
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeTitleSm
                font.bold: true
            }

            Rectangle {
                color: Theme.surfaceHigh
                radius: StyleConstants.radiusSm
                implicitWidth: trkBadge.implicitWidth + 12
                implicitHeight: 20
                Text {
                    id: trkBadge
                    anchors.centerIn: parent
                    text: root.hasOwnShip
                          ? ownShipModel.name
                          : (root.hasTrack ? ("TRK " + root.trk.trackId) : (root.hasBearing ? root.brg.lobId : "NO HOOK"))
                    color: (root.hasOwnShip || root.hasTrack || root.hasBearing) ? root.allColor : Theme.textSecondary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeBody
                    font.bold: true
                }
            }

            Item { Layout.fillWidth: true }

            Text {
                text: root.hasOwnShip
                      ? "OWN SHIP NAV"
                      : (root.hasTrack ? root.trk.sensorSource : (root.hasBearing ? "AN/BRD-7 DF" : "DBL-CLICK UNHOOKS"))
                color: Theme.primary
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeLabel
                elide: Text.ElideRight
                Layout.maximumWidth: 150
            }
        }

        // Fixed 4-column specification table (21% | 31% | 21% | 27%)
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 4 * 28
            color: Theme.surfaceLowest
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusSm
            clip: true

            readonly property var rowsData: root.hasOwnShip ? [
                {
                    k1: "VESSEL",
                    v1: ownShipModel.name,
                    k2: "IFF / ID",
                    v2: "OWN SHIP",
                    v2Color: Theme.primary
                },
                {
                    k1: "LATITUDE",
                    v1: ownShipModel.formattedLatitude,
                    k2: "LONGITUDE",
                    v2: ownShipModel.formattedLongitude,
                    v2Color: Theme.textPrimary
                },
                {
                    k1: "CRS / SPD",
                    v1: root.pad3(ownShipModel.course) + "° / " + Number(ownShipModel.speed).toFixed(1) + " KT",
                    k2: "HDG / DPT",
                    v2: root.pad3(ownShipModel.heading) + "° / " + ownShipModel.depth,
                    v2Color: Theme.textPrimary
                },
                {
                    k1: "UTC TIME",
                    v1: simClock.utcString,
                    k2: "STATUS",
                    v2: simClock.running ? "ACTIVE (" + simClock.speedMultiplier + "x)" : "PAUSED",
                    v2Color: simClock.running ? Theme.primary : Theme.unknown
                }
            ] : (root.hasBearing ? [
                {
                    k1: "LABEL",
                    v1: root.brg.label,
                    k2: "IFF / ID",
                    v2: root.brg.allegianceLabel,
                    v2Color: root.allColor
                },
                {
                    k1: "BEARING",
                    v1: root.pad3(root.brg.bearingDeg) + "° (TRUE)",
                    k2: "SENSOR",
                    v2: "AN/BRD-7 LOB",
                    v2Color: Theme.textPrimary
                },
                {
                    k1: "ORIGIN",
                    v1: root.brg.originText,
                    k2: "CROSS FIX",
                    v2: root.brg.fixText,
                    v2Color: Theme.textPrimary
                },
                {
                    k1: "MODE",
                    v1: "DF / LOB",
                    k2: "STATUS",
                    v2: "HOOKED LOB",
                    v2Color: Theme.primary
                }
            ] : [
                {
                    k1: "CLASS",
                    v1: root.hasTrack ? root.trk.classification : "--",
                    k2: "IFF / ID",
                    v2: root.hasTrack ? root.trk.allegianceLabel : "--",
                    v2Color: root.hasTrack ? root.allColor : Theme.textSecondary
                },
                {
                    k1: "BRG / RNG",
                    v1: root.hasTrack ? (root.pad3(root.trk.bearing) + "° / " + Number(root.trk.range).toFixed(1) + " NM") : "--",
                    k2: "CRS / SPD",
                    v2: root.hasTrack ? (root.pad3(root.trk.course) + "° / " + Math.round(root.trk.speed) + " KT") : "--",
                    v2Color: Theme.textPrimary
                },
                {
                    k1: "CPA / TCPA",
                    v1: root.hasTrack ? (root.trk.cpaText + " / " + root.trk.tcpaText) : "--",
                    k2: "TACTIC",
                    v2: root.hasTrack ? (root.trk.quality + "% · " + (root.trk.activeTactic || root.trk.status)) : "--",
                    v2Color: (root.hasTrack && (root.trk.activeTactic === "INTERCEPT" || root.trk.activeTactic === "ZIG-ZAG" || root.trk.activeTactic === "SURGE" || root.trk.activeTactic === "EMCON")) ? Theme.unknown : Theme.textPrimary
                },
                {
                    k1: "ALT / DPT",
                    v1: root.hasTrack ? root.trk.altitudeDepth : "--",
                    k2: "DETECTED",
                    v2: root.hasTrack ? root.trk.detectedTime : "--",
                    v2Color: Theme.textPrimary
                }
            ])

            Column {
                anchors.fill: parent
                Repeater {
                    model: parent.parent.rowsData
                    delegate: Item {
                        width: parent.width
                        height: 28

                        Row {
                            anchors.fill: parent
                            Rectangle {
                                width: Math.floor(parent.width * 0.21)
                                height: 28
                                color: Theme.surfaceLow
                                Text {
                                    anchors.fill: parent; anchors.leftMargin: 6; anchors.rightMargin: 4
                                    verticalAlignment: Text.AlignVCenter
                                    text: modelData.k1
                                    color: Theme.textSecondary
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    elide: Text.ElideRight
                                }
                            }
                            Rectangle { width: 1; height: 28; color: Theme.border }
                            Item {
                                width: Math.floor(parent.width * 0.31) - 1
                                height: 28
                                Text {
                                    anchors.fill: parent; anchors.leftMargin: 6; anchors.rightMargin: 4
                                    verticalAlignment: Text.AlignVCenter
                                    text: modelData.v1
                                    color: Theme.textPrimary
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    elide: Text.ElideRight
                                }
                            }
                            Rectangle { width: 1; height: 28; color: Theme.border }
                            Rectangle {
                                width: Math.floor(parent.width * 0.21) - 1
                                height: 28
                                color: Theme.surfaceLow
                                Text {
                                    anchors.fill: parent; anchors.leftMargin: 6; anchors.rightMargin: 4
                                    verticalAlignment: Text.AlignVCenter
                                    text: modelData.k2
                                    color: Theme.textSecondary
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    elide: Text.ElideRight
                                }
                            }
                            Rectangle { width: 1; height: 28; color: Theme.border }
                            Item {
                                width: parent.width - Math.floor(parent.width * 0.21) - Math.floor(parent.width * 0.31) - Math.floor(parent.width * 0.21) - 1
                                height: 28
                                Text {
                                    anchors.fill: parent; anchors.leftMargin: 4; anchors.rightMargin: 6
                                    verticalAlignment: Text.AlignVCenter
                                    horizontalAlignment: Text.AlignRight
                                    text: modelData.v2
                                    color: modelData.v2Color
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    elide: Text.ElideRight
                                }
                            }
                        }

                        Rectangle {
                            visible: index < 3
                            anchors.bottom: parent.bottom; anchors.left: parent.left; anchors.right: parent.right
                            height: 1; color: Theme.border
                        }
                    }
                }
            }
        }

        // Action Buttons for Track (or unhooked state)
        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            visible: !root.hasBearing && !root.hasOwnShip

            Rectangle {
                Layout.fillWidth: true; height: 28; radius: StyleConstants.radiusSm
                color: root.isCentered ? Theme.primary : Theme.surfaceHigh
                border.width: 1; border.color: root.hasTrack ? Theme.primary : Theme.border
                opacity: root.hasTrack ? 1.0 : 0.5
                Text {
                    anchors.centerIn: parent
                    text: root.isCentered ? "Centered (Reset)" : "Ball Tab"
                    color: root.isCentered ? Theme.onPrimary : Theme.primary
                    font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; enabled: root.hasTrack; onClicked: simEngine.toggleBallTab(root.trk.trackId) }
            }

            Rectangle {
                Layout.fillWidth: true; height: 28; radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                opacity: root.hasTrack ? 1.0 : 0.5
                Text {
                    anchors.centerIn: parent; text: "Interrogate IFF"
                    color: Theme.textPrimary; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; enabled: root.hasTrack; onClicked: simEngine.interrogateSelectedTrack() }
            }

            Rectangle {
                Layout.preferredWidth: 74; height: 28; radius: StyleConstants.radiusSm
                color: Theme.hostileContainer; border.width: 1; border.color: Theme.hostile
                opacity: root.hasTrack ? 1.0 : 0.5
                Text {
                    anchors.centerIn: parent; text: "Drop"
                    color: Theme.onHostileContainer; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; enabled: root.hasTrack; onClicked: simEngine.dropSelectedTrack() }
            }
        }

        // Per-Target Threat Strategy Override Row (when Track is hooked)
        RowLayout {
            Layout.fillWidth: true
            spacing: 4
            visible: root.hasTrack

            Text {
                text: "AI:"
                color: Theme.textSecondary
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeMicro
            }

            Repeater {
                model: [
                    { mode: "AUTO", lbl: "AUTO" },
                    { mode: "ATTACK", lbl: "ATK" },
                    { mode: "ESCAPE", lbl: "ESC" },
                    { mode: "ANOMALY", lbl: "ANM" },
                    { mode: "PATROL", lbl: "PAT" },
                    { mode: "MANUAL", lbl: "MAN" }
                ]
                delegate: Rectangle {
                    Layout.fillWidth: true
                    height: 22
                    radius: StyleConstants.radiusSm
                    readonly property bool isMode: root.hasTrack && root.trk.behaviorMode === modelData.mode
                    color: isMode ? (modelData.mode === "ATTACK" ? Theme.hostileContainer : (modelData.mode === "ANOMALY" ? Theme.unknownContainer : Theme.surfaceHigh)) : Theme.surfaceLowest
                    border.width: 1
                    border.color: isMode ? (modelData.mode === "ATTACK" ? Theme.hostile : (modelData.mode === "ANOMALY" ? Theme.unknown : Theme.primary)) : Theme.border

                    Text {
                        anchors.centerIn: parent
                        text: modelData.lbl
                        color: isMode ? Theme.textPrimary : Theme.textSecondary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: 9
                        font.bold: isMode
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: simEngine.setTrackBehavior(root.trk.trackId, modelData.mode)
                    }
                }
            }
        }

        // Action Buttons for Hooked Own Ship
        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            visible: root.hasOwnShip

            Rectangle {
                Layout.fillWidth: true; height: 28; radius: StyleConstants.radiusSm
                color: root.isOwnCentered ? Theme.primary : Theme.surfaceHigh
                border.width: 1; border.color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: root.isOwnCentered ? "Centered" : "Center Own Ship"
                    color: root.isOwnCentered ? Theme.onPrimary : Theme.primary
                    font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: simEngine.resetCenter() }
            }

            Rectangle {
                Layout.fillWidth: true; height: 28; radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                Text {
                    anchors.centerIn: parent; text: "Edit Own Ship"
                    color: Theme.textPrimary; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: root.editOwnShipRequested() }
            }

            Rectangle {
                Layout.preferredWidth: 74; height: 28; radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                Text {
                    anchors.centerIn: parent; text: "Unhook"
                    color: Theme.textSecondary; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: simEngine.clearSelection() }
            }
        }

        // Action Buttons for Hooked Bearing (LOB)
        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            visible: root.hasBearing

            Rectangle {
                Layout.fillWidth: true; height: 28; radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                Text {
                    anchors.centerIn: parent; text: "Center Own Ship"
                    color: Theme.textPrimary; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: simEngine.resetCenter() }
            }

            Rectangle {
                Layout.preferredWidth: 82; height: 28; radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                Text {
                    anchors.centerIn: parent; text: "Unhook"
                    color: Theme.textSecondary; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: simEngine.clearSelection() }
            }

            Rectangle {
                Layout.preferredWidth: 94; height: 28; radius: StyleConstants.radiusSm
                color: Theme.hostileContainer; border.width: 1; border.color: Theme.hostile
                Text {
                    anchors.centerIn: parent; text: "Drop LOB"
                    color: Theme.onHostileContainer; font.family: StyleConstants.fontSans; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: simEngine.dropSelectedBearing() }
            }
        }
    }
}
