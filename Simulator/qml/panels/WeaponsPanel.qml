import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

ScrollView {
    id: root
    clip: true
    contentWidth: availableWidth

    signal openWeaponConfig(string weaponId)
    signal openFullConfig()

    ColumnLayout {
        width: root.availableWidth
        spacing: 10

        Item { height: 2 }

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10

            Text {
                text: "WEAPONS BAY (SIMULATED)"
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeTitleSm
                font.bold: true
            }
            Item { Layout.fillWidth: true }
            Text {
                text: weaponModel.count + " LAUNCHERS"
                color: Theme.hostile
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeLabel
            }
        }

        Text {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            text: "Non-operational simulation status only. No live fire control or external hardware links."
            color: Theme.textSecondary
            font.pixelSize: StyleConstants.fontSizeMicro
            wrapMode: Text.WordWrap
        }

        Column {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            spacing: 8

            Repeater {
                model: weaponModel
                delegate: Rectangle {
                    width: parent.width
                    implicitHeight: wCol.implicitHeight + 14
                    color: Theme.surfaceLowest
                    border.width: 1
                    border.color: model.enabled ? Theme.border : Theme.outlineStrong
                    radius: StyleConstants.radiusMd
                    opacity: model.enabled ? 1.0 : 0.65

                    ColumnLayout {
                        id: wCol
                        anchors.fill: parent
                        anchors.margins: 7
                        spacing: 4

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 6

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2

                                Text {
                                    Layout.fillWidth: true
                                    text: model.fullName
                                    color: Theme.textPrimary
                                    font.family: StyleConstants.fontSans
                                    font.pixelSize: StyleConstants.fontSizeBody
                                    font.bold: true
                                    elide: Text.ElideRight
                                }
                                Text {
                                    Layout.fillWidth: true
                                    text: model.ammoSummary + " · " + model.health
                                    color: Theme.textSecondary
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeMicro
                                    elide: Text.ElideRight
                                }
                            }

                            // Armed / Safe Badge
                            Rectangle {
                                id: armedBadge
                                readonly property bool isArmed: model.enabled && model.safetyState === "ARMED"
                                color: armedBadge.isArmed ? Theme.hostileContainer : Theme.surfaceHigh
                                radius: StyleConstants.radiusSm
                                implicitWidth: stateTxt.implicitWidth + 12
                                implicitHeight: 22

                                Text {
                                    id: stateTxt
                                    anchors.centerIn: parent
                                    text: model.enabled ? model.safetyState : "DISABLED"
                                    color: armedBadge.isArmed ? Theme.hostile : Theme.textSecondary
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeMicro
                                    font.bold: true
                                }
                            }

                            // Per-launcher config button
                            Rectangle {
                                width: cfgLbl.implicitWidth + 12
                                height: 22
                                radius: StyleConstants.radiusSm
                                color: Theme.surfaceHigh
                                border.width: 1
                                border.color: Theme.border

                                Text {
                                    id: cfgLbl
                                    anchors.centerIn: parent
                                    text: "Config"
                                    color: Theme.primary
                                    font.pixelSize: StyleConstants.fontSizeMicro
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: root.openWeaponConfig(model.weaponId)
                                }
                            }
                        }
                    }
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            height: 32
            radius: StyleConstants.radiusSm
            color: Theme.primary
            Text {
                anchors.centerIn: parent
                text: "Open Weapons & Sensors Config"
                color: Theme.onPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeBody
                font.bold: true
            }
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: root.openFullConfig()
            }
        }

        Item { height: 10 }
    }
}
