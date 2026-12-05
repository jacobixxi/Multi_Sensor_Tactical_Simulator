import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

ScrollView {
    id: root
    clip: true
    contentWidth: availableWidth

    signal openScenarioBuilderRequested()

    ColumnLayout {
        width: root.availableWidth
        spacing: 10

        Item { height: 2 }

        // Header + Scenario Builder Trigger
        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            spacing: 8

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 1
                Text {
                    text: "SCENARIO MANAGER"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeTitleSm
                    font.bold: true
                }
                Text {
                    text: "Active: " + simEngine.activeScenarioName + (simClock.running ? " (RUNNING)" : " (STOPPED)")
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }

            Rectangle {
                width: sbTxt.implicitWidth + 16
                height: 26
                radius: StyleConstants.radiusSm
                color: Theme.primary
                Text {
                    id: sbTxt
                    anchors.centerIn: parent
                    text: "Scenario Builder"
                    color: Theme.onPrimary
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: true
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.openScenarioBuilderRequested()
                }
            }
        }

        // Start / Stop Scenario Playback Bar
        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            spacing: 8

            Rectangle {
                Layout.fillWidth: true
                height: 26
                radius: StyleConstants.radiusSm
                color: simClock.running ? Theme.surfaceHigh : Theme.primary
                border.width: 1
                border.color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Start Scenario"
                    color: simClock.running ? Theme.primary : Theme.onPrimary
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: true
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: simEngine.startScenario()
                }
            }
            Rectangle {
                Layout.fillWidth: true
                height: 26
                radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh
                border.width: 1
                border.color: Theme.border
                Text {
                    anchors.centerIn: parent
                    text: "Stop Scenario"
                    color: Theme.textPrimary
                    font.pixelSize: StyleConstants.fontSizeLabel
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: simEngine.stopScenario()
                }
            }
        }

        // Target Random Threat AI Card
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: aiCol.implicitHeight + 16
            color: Theme.surface
            border.width: 1
            border.color: simEngine.randomBehaviorEnabled ? Theme.unknown : Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                id: aiCol
                anchors.fill: parent
                anchors.margins: 8
                spacing: 6

                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        text: "THREAT AI & RANDOM BEHAVIOR"
                        color: Theme.textPrimary
                        font.pixelSize: StyleConstants.fontSizeLabel
                        font.bold: true
                    }
                    Item { Layout.fillWidth: true }
                    Text {
                        text: simEngine.randomBehaviorEnabled ? "ACTIVE" : "MANUAL"
                        color: simEngine.randomBehaviorEnabled ? Theme.unknown : Theme.textSecondary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeMicro
                        font.bold: true
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 6

                    Rectangle {
                        Layout.fillWidth: true
                        height: 26
                        radius: StyleConstants.radiusSm
                        color: simEngine.randomBehaviorEnabled ? Theme.unknownContainer : Theme.surfaceLowest
                        border.width: 1
                        border.color: simEngine.randomBehaviorEnabled ? Theme.unknown : Theme.border
                        Text {
                            anchors.centerIn: parent
                            text: simEngine.randomBehaviorEnabled ? "Random Behavior: ON" : "Random Behavior: OFF"
                            color: simEngine.randomBehaviorEnabled ? Theme.unknown : Theme.textPrimary
                            font.pixelSize: StyleConstants.fontSizeMicro
                            font.bold: simEngine.randomBehaviorEnabled
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: simEngine.randomBehaviorEnabled = !simEngine.randomBehaviorEnabled
                        }
                    }

                    Rectangle {
                        Layout.preferredWidth: 118
                        height: 26
                        radius: StyleConstants.radiusSm
                        color: Theme.surfaceHigh
                        border.width: 1
                        border.color: Theme.primary
                        Text {
                            anchors.centerIn: parent
                            text: "Randomize Threats"
                            color: Theme.primary
                            font.pixelSize: StyleConstants.fontSizeMicro
                            font.bold: true
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: simEngine.randomizeAllBehaviors()
                        }
                    }
                }

                RowLayout {
                    id: aiSummaryRow
                    Layout.fillWidth: true
                    spacing: 8
                    readonly property var sum: simEngine.behaviorSummary
                    Text { text: "ATK: " + (aiSummaryRow.sum.attack || 0); color: Theme.hostile; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                    Text { text: "ESC: " + (aiSummaryRow.sum.escape || 0); color: Theme.friendly; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                    Text { text: "ANM: " + (aiSummaryRow.sum.anomaly || 0); color: Theme.unknown; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                    Text { text: "PAT: " + (aiSummaryRow.sum.patrol || 0); color: Theme.neutral; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                }
            }
        }

        // Saved JSON Scenarios
        ColumnLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            spacing: 6

            RowLayout {
                Layout.fillWidth: true
                Text {
                    text: "SAVED SCENARIOS (JSON)"
                    color: Theme.textSecondary
                    font.pixelSize: StyleConstants.fontSizeMicro
                    font.bold: true
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: String(configManager.savedScenarios.length)
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeLabel
                }
            }

            Repeater {
                model: configManager.savedScenarios
                delegate: Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 42
                    color: Theme.surfaceLowest
                    border.width: 1
                    border.color: Theme.border
                    radius: StyleConstants.radiusSm

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 8
                        anchors.rightMargin: 8
                        spacing: 6

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 1
                            Text {
                                Layout.fillWidth: true
                                text: modelData.name
                                color: Theme.textPrimary
                                font.pixelSize: StyleConstants.fontSizeBody
                                font.bold: true
                                elide: Text.ElideRight
                            }
                            Text {
                                Layout.fillWidth: true
                                text: modelData.trackCount + " TRKS · " + (modelData.description || "")
                                color: Theme.textSecondary
                                font.family: StyleConstants.fontMono
                                font.pixelSize: StyleConstants.fontSizeMicro
                                elide: Text.ElideRight
                            }
                        }

                        Rectangle {
                            width: 44
                            height: 22
                            radius: StyleConstants.radiusSm
                            color: Theme.primary
                            Text { anchors.centerIn: parent; text: "Load"; color: Theme.onPrimary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: simEngine.loadSavedScenario(modelData.fileName)
                            }
                        }
                        Rectangle {
                            width: 34
                            height: 22
                            radius: StyleConstants.radiusSm
                            color: Theme.surfaceHigh
                            border.width: 1
                            border.color: Theme.border
                            Text { anchors.centerIn: parent; text: "Del"; color: Theme.hostile; font.pixelSize: StyleConstants.fontSizeMicro }
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: simEngine.deleteSavedScenario(modelData.fileName)
                            }
                        }
                    }
                }
            }
        }

        // Quick Inject Simulated Contact
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: injCol.implicitHeight + 20
            color: Theme.surface
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                id: injCol
                anchors.fill: parent
                anchors.margins: 10
                spacing: 8

                RowLayout {
                    Layout.fillWidth: true
                    Text { text: "QUICK INJECT CONTACT"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeTitleSm; font.bold: true }
                    Item { Layout.fillWidth: true }
                    Text { text: "REAL-TIME"; color: Theme.textSecondary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: 8
                    rowSpacing: 6

                    Text { text: "CATEGORY"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "ALLEGIANCE"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    ComboBox {
                        id: injCat
                        Layout.fillWidth: true
                        implicitHeight: 28
                        model: ["SRF — Surface", "AIR — Aircraft", "SUB — Subsurface"]
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeMicro
                    }
                    ComboBox {
                        id: injAll
                        Layout.fillWidth: true
                        implicitHeight: 28
                        model: ["UNKNOWN", "HOSTILE", "FRIENDLY", "NEUTRAL"]
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeMicro
                    }

                    Text { text: "BEARING (°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "RANGE (NM)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    TextField {
                        id: injBrg
                        Layout.fillWidth: true; implicitHeight: 28; text: "285"
                        color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                        validator: DoubleValidator { bottom: 0; top: 359.9 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                    TextField {
                        id: injRng
                        Layout.fillWidth: true; implicitHeight: 28; text: "38.5"
                        color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                        validator: DoubleValidator { bottom: 0.5; top: 500 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }

                    Text { text: "COURSE (°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "SPEED (KT)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    TextField {
                        id: injCrs
                        Layout.fillWidth: true; implicitHeight: 28; text: "105"
                        color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                        validator: DoubleValidator { bottom: 0; top: 359.9 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                    TextField {
                        id: injSpd
                        Layout.fillWidth: true; implicitHeight: 28; text: "24"
                        color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                        validator: DoubleValidator { bottom: 0; top: 1500 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 30
                    radius: StyleConstants.radiusSm
                    color: Theme.primary
                    Text {
                        anchors.centerIn: parent
                        text: "Inject Target"
                        color: Theme.onPrimary
                        font.pixelSize: StyleConstants.fontSizeBody
                        font.bold: true
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            var cats = ["SRF", "AIR", "SUB"]
                            var alls = ["UNK", "HST", "FRD", "NEU"]
                            var cat = cats[injCat.currentIndex] || "SRF"
                            var all = alls[injAll.currentIndex] || "UNK"
                            simEngine.injectTrack(cat, all, "", "",
                                                  parseFloat(injBrg.text) || 0,
                                                  parseFloat(injRng.text) || 25,
                                                  parseFloat(injCrs.text) || 0,
                                                  parseFloat(injSpd.text) || 10)
                        }
                    }
                }
            }
        }

        // Training Scenarios Presets
        ColumnLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            spacing: 6

            Text { text: "TRAINING SCENARIOS"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeTitleSm; font.bold: true }

            Repeater {
                model: [
                    { key: "littoral", label: "Littoral Surface & Air", count: "7 TRKS", accent: Theme.primary },
                    { key: "asw", label: "ASW Subsurface Ambush", count: "5 TRKS", accent: Theme.neutral },
                    { key: "strait", label: "Strait Intercept Alpha", count: "4 TRKS", accent: Theme.unknown }
                ]
                delegate: Rectangle {
                    Layout.fillWidth: true
                    height: 32
                    color: Theme.surfaceLowest
                    border.width: 1
                    border.color: Theme.border
                    radius: StyleConstants.radiusSm
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 10
                        anchors.rightMargin: 10
                        Text { Layout.fillWidth: true; text: modelData.label; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeBody }
                        Text { text: modelData.count; color: modelData.accent; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel }
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: simEngine.loadPresetScenario(modelData.key)
                    }
                }
            }
        }

        Item { height: 10 }
    }
}
