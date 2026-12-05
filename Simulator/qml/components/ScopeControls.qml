import QtQuick 2.12
import QtQuick.Layouts 1.12
import "../styles"

Rectangle {
    id: root
    color: Theme.surface
    implicitHeight: 44

    readonly property bool compactMode: width < 1380
    readonly property int ctrlHeight: 28
    readonly property int hPad: compactMode ? 10 : 14

    signal openSensorsWeaponsRequested()
    signal openScenariosRequested()

    // Top border separator
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        color: Theme.border
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.compactMode ? 12 : 18
        anchors.rightMargin: root.compactMode ? 12 : 18
        spacing: root.compactMode ? 10 : 16

        // LEFT GROUP: Display Overlays + Scope Orientation
        Row {
            Layout.alignment: Qt.AlignVCenter
            spacing: root.compactMode ? 5 : 8

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "DISPLAY"
                color: Theme.textSecondary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeLabel
                font.bold: true
            }

            Repeater {
                model: [
                    { key: "labels", label: "Labels", active: simEngine.showLabels },
                    { key: "vectors", label: "Vectors", active: simEngine.showVectors },
                    { key: "bearings", label: "Bearings", active: simEngine.showBearings },
                    { key: "rings", label: "Rings", active: simEngine.showRings },
                    { key: "grid", label: "Grid", active: simEngine.showGrid }
                ]
                delegate: Rectangle {
                    height: root.ctrlHeight
                    width: ovTxt.implicitWidth + root.hPad * 2
                    radius: StyleConstants.radiusSm
                    color: modelData.active ? Theme.surfaceHigh : (ovMouse.containsMouse ? Theme.surface : Theme.surfaceLowest)
                    border.width: 1
                    border.color: modelData.active ? Theme.primary : Theme.border

                    Text {
                        id: ovTxt
                        anchors.centerIn: parent
                        text: modelData.label
                        color: modelData.active ? Theme.primary : Theme.textSecondary
                        font.family: StyleConstants.fontSans
                        font.pixelSize: StyleConstants.fontSizeLabel
                        font.bold: modelData.active
                    }

                    MouseArea {
                        id: ovMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            if (modelData.key === "labels") simEngine.showLabels = !simEngine.showLabels
                            else if (modelData.key === "vectors") simEngine.showVectors = !simEngine.showVectors
                            else if (modelData.key === "bearings") simEngine.showBearings = !simEngine.showBearings
                            else if (modelData.key === "rings") simEngine.showRings = !simEngine.showRings
                            else if (modelData.key === "grid") simEngine.showGrid = !simEngine.showGrid
                        }
                    }
                }
            }

            Rectangle {
                height: root.ctrlHeight
                width: 86
                radius: StyleConstants.radiusSm
                color: orientMouse.containsMouse ? Theme.surfaceHigh : Theme.surfaceLowest
                border.width: 1
                border.color: Theme.border

                Text {
                    anchors.centerIn: parent
                    text: simEngine.northUp ? "North-Up" : "Head-Up"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeLabel
                }

                MouseArea {
                    id: orientMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: simEngine.northUp = !simEngine.northUp
                }
            }

            Rectangle {
                height: root.ctrlHeight
                width: aiTxt.implicitWidth + root.hPad * 2
                radius: StyleConstants.radiusSm
                color: simEngine.randomBehaviorEnabled ? Theme.unknownContainer : (aiMouse.containsMouse ? Theme.surface : Theme.surfaceLowest)
                border.width: 1
                border.color: simEngine.randomBehaviorEnabled ? Theme.unknown : Theme.border

                Text {
                    id: aiTxt
                    anchors.centerIn: parent
                    text: simEngine.randomBehaviorEnabled ? "Threat AI: ON" : "Threat AI"
                    color: simEngine.randomBehaviorEnabled ? Theme.unknown : Theme.textSecondary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: simEngine.randomBehaviorEnabled
                }

                MouseArea {
                    id: aiMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: simEngine.randomBehaviorEnabled = !simEngine.randomBehaviorEnabled
                }
            }
        }

        Item { Layout.fillWidth: true }
        Rectangle { Layout.alignment: Qt.AlignVCenter; width: 1; height: 22; color: Theme.border }
        Item { Layout.fillWidth: true }

        // RIGHT GROUP: Sensors & Weapons, Scenarios, Sim Playback & Theme
        Row {
            Layout.alignment: Qt.AlignVCenter
            spacing: root.compactMode ? 6 : 8

            Rectangle {
                height: root.ctrlHeight
                width: swTxt.implicitWidth + root.hPad * 2
                radius: StyleConstants.radiusSm
                color: swMouse.containsMouse ? Theme.surfaceHighest : Theme.surfaceHigh
                border.width: 1
                border.color: Theme.primary

                Text {
                    id: swTxt
                    anchors.centerIn: parent
                    text: "Sensors & Weapons"
                    color: Theme.primary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: true
                }
                MouseArea {
                    id: swMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.openSensorsWeaponsRequested()
                }
            }

            Rectangle {
                height: root.ctrlHeight
                width: scnTxt.implicitWidth + root.hPad * 2
                radius: StyleConstants.radiusSm
                color: scnMouse.containsMouse ? Theme.surfaceHighest : Theme.surfaceHigh
                border.width: 1
                border.color: Theme.border

                Text {
                    id: scnTxt
                    anchors.centerIn: parent
                    text: "Scenarios"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea {
                    id: scnMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.openScenariosRequested()
                }
            }

            Rectangle {
                height: root.ctrlHeight
                width: 92
                radius: StyleConstants.radiusSm
                color: Theme.primary
                border.width: 1
                border.color: Theme.primary
                opacity: simMouse.containsMouse ? 0.9 : 1.0

                Text {
                    anchors.centerIn: parent
                    text: simClock.running ? "Pause Sim" : "Run Sim"
                    color: Theme.onPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: true
                }
                MouseArea {
                    id: simMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: simEngine.toggleSimRunning()
                }
            }

            Rectangle {
                height: root.ctrlHeight
                width: 64
                radius: StyleConstants.radiusSm
                color: thmMouse.containsMouse ? Theme.surfaceHighest : Theme.surfaceHigh
                border.width: 1
                border.color: Theme.border

                Text {
                    anchors.centerIn: parent
                    text: settingsManager.darkTheme ? "Light" : "Dark"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea {
                    id: thmMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: settingsManager.darkTheme = !settingsManager.darkTheme
                }
            }
        }
    }
}
