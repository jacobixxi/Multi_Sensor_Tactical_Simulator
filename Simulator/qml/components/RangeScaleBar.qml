import QtQuick 2.12
import QtQuick.Layouts 1.12
import "../styles"

Rectangle {
    id: root
    color: Theme.surface
    implicitHeight: 44

    readonly property bool compactMode: width < 1380

    function formatRange(val) {
        if (Math.abs(val - Math.round(val)) < 0.001)
            return String(Math.round(val))
        return Number(val.toFixed(1)).toString()
    }

    // Bottom border separator
    Rectangle {
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        color: Theme.border
    }

    Item {
        anchors.fill: parent
        anchors.leftMargin: root.compactMode ? 12 : 18
        anchors.rightMargin: root.compactMode ? 12 : 18

        // Left Badge: Simulator & Own Ship UTC Summary
        Row {
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            spacing: 8

            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: 8
                height: 8
                radius: 4
                color: simClock.running ? Theme.primary : Theme.unknown
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "SIMULATOR · " + ownShipModel.name
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeLabel
                font.bold: true
            }
            Text {
                visible: !root.compactMode
                anchors.verticalCenter: parent.verticalCenter
                text: simClock.utcString
                color: Theme.textSecondary
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeLabel
            }
        }

        // TOP-CENTER BAR: Minimal Bold Range Stepper [ - | 64 NM | + ]
        Rectangle {
            anchors.centerIn: parent
            width: 176
            height: 30
            color: Theme.surfaceLowest
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusSm
            clip: true

            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.NoButton
                onWheel: simEngine.stepRange(wheel.angleDelta.y > 0 ? -1 : 1)
            }

            RowLayout {
                anchors.fill: parent
                spacing: 0

                // Decrease Range (-)
                Rectangle {
                    Layout.preferredWidth: 38
                    Layout.fillHeight: true
                    readonly property bool atMin: simEngine.rangeExp <= -1
                    color: decMouse.containsMouse && !atMin ? Theme.surfaceHigh : "transparent"

                    Text {
                        anchors.centerIn: parent
                        text: "−"
                        color: parent.atMin ? Theme.border : Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: 16
                        font.bold: true
                    }
                    MouseArea {
                        id: decMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: parent.atMin ? Qt.ArrowCursor : Qt.PointingHandCursor
                        enabled: !parent.atMin
                        onClicked: simEngine.stepRange(-1)
                    }
                }

                Rectangle { Layout.preferredWidth: 1; Layout.fillHeight: true; color: Theme.border }

                // Bold Range Value (e.g. 64 NM)
                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    Text {
                        anchors.centerIn: parent
                        text: root.formatRange(simEngine.maxRangeNM) + " NM"
                        color: Theme.primary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: 14
                        font.bold: true
                    }
                }

                Rectangle { Layout.preferredWidth: 1; Layout.fillHeight: true; color: Theme.border }

                // Increase Range (+)
                Rectangle {
                    Layout.preferredWidth: 38
                    Layout.fillHeight: true
                    readonly property bool atMax: simEngine.rangeExp >= 12
                    color: incMouse.containsMouse && !atMax ? Theme.surfaceHigh : "transparent"

                    Text {
                        anchors.centerIn: parent
                        text: "+"
                        color: parent.atMax ? Theme.border : Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: 16
                        font.bold: true
                    }
                    MouseArea {
                        id: incMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: parent.atMax ? Qt.ArrowCursor : Qt.PointingHandCursor
                        enabled: !parent.atMax
                        onClicked: simEngine.stepRange(1)
                    }
                }
            }
        }

        // Right Badge: Track Count & Sim Speed
        Row {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            spacing: 8

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: trackModel.visibleCount + " TRKS"
                color: Theme.textSecondary
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeLabel
            }
            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: spdTxt.implicitWidth + 12
                height: 22
                radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh
                border.width: 1
                border.color: Theme.border
                Text {
                    id: spdTxt
                    anchors.centerIn: parent
                    text: simClock.speedMultiplier + "x"
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                    font.bold: true
                }
            }
        }
    }
}
