import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import QtQuick.Window 2.12
import "styles"
import "components"
import "panels"
import "dialogs"
import "pages"

ApplicationWindow {
    id: window
    visible: true
    width: Math.min(1920, Screen.desktopAvailableWidth > 0 ? Screen.desktopAvailableWidth : 1920)
    height: Math.min(1080, Screen.desktopAvailableHeight > 0 ? Screen.desktopAvailableHeight : 1080)
    minimumWidth: 1120
    minimumHeight: 680
    title: "Multi-Sensor Tactical Simulator"
    color: Theme.background

    property bool showSensorsWeaponsPage: false

    Component.onCompleted: {
        Theme.darkMode = settingsManager.darkTheme
    }

    Connections {
        target: settingsManager
        onDarkThemeChanged: Theme.darkMode = settingsManager.darkTheme
    }

    // MAIN WORKSTATION VIEW (Top Range Scale Bar + PPI Scope + Right Rail + Bottom Command Bar)
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        visible: !window.showSensorsWeaponsPage

        // Top Center Range Scale Bar
        RangeScaleBar {
            Layout.fillWidth: true
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // LEFT AREA (~67% width): 360-degree Circular PPI Scope
            Rectangle {
                Layout.preferredWidth: parent.width * 0.67
                Layout.fillHeight: true
                color: Theme.scopeBayBackground

                PPIScope {
                    id: ppiScope
                    anchors.fill: parent
                    anchors.margins: 4
                }

                StatusBar {
                    anchors.fill: parent
                    cursorReadout: ppiScope.cursorReadout
                    onEditOwnShipRequested: ownShipEditor.openDialog()
                }

                Rectangle {
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    width: 1
                    color: Theme.border
                }
            }

            // RIGHT CONTROL RAIL (~33% width): 6 Tabs in Exact Order
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: Theme.surfaceLow

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0

                    // 6-Tab Bar: Tracks | Sensors | Weapons | Config | Scenario | Signal
                    Rectangle {
                        Layout.fillWidth: true
                        height: 36
                        color: Theme.surface

                        Row {
                            anchors.fill: parent
                            readonly property real tabW: width / 6.0

                            Repeater {
                                model: ["Tracks", "Sensors", "Weapons", "Config", "Scenario", "Signal"]
                                delegate: Rectangle {
                                    width: parent.tabW
                                    height: 36
                                    readonly property bool isSel: rightStack.currentIndex === index
                                    color: isSel ? Theme.surfaceLow : Theme.surface

                                    Text {
                                        anchors.centerIn: parent
                                        text: modelData
                                        color: isSel ? Theme.primary : Theme.textSecondary
                                        font.family: StyleConstants.fontSans
                                        font.pixelSize: StyleConstants.fontSizeLabel
                                        font.bold: isSel
                                        elide: Text.ElideRight
                                    }

                                    Rectangle {
                                        visible: isSel
                                        anchors.bottom: parent.bottom
                                        anchors.left: parent.left
                                        anchors.right: parent.right
                                        height: 2
                                        color: Theme.primary
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: rightStack.currentIndex = index
                                    }
                                }
                            }
                        }

                        Rectangle {
                            anchors.bottom: parent.bottom
                            anchors.left: parent.left
                            anchors.right: parent.right
                            height: 1
                            color: Theme.border
                        }
                    }

                    // Tab Content Panels
                    StackLayout {
                        id: rightStack
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        currentIndex: 0

                        TracksPanel {
                            onEditOwnShipRequested: ownShipEditor.openDialog()
                        }
                        SensorsPanel {}
                        WeaponsPanel {
                            onOpenWeaponConfig: {
                                swPage.loadSystem("WEAPON", weaponId)
                                window.showSensorsWeaponsPage = true
                            }
                            onOpenFullConfig: {
                                swPage.loadSystem("SENSOR", "AIR_RDR")
                                window.showSensorsWeaponsPage = true
                            }
                        }
                        ConfigPanel {}
                        ScenarioPanel {
                            onOpenScenarioBuilderRequested: scenarioBuilder.openDialog()
                        }
                        SignalPanel {}
                    }
                }
            }
        }

        // Bottom Command Bar
        ScopeControls {
            Layout.fillWidth: true
            onOpenSensorsWeaponsRequested: {
                swPage.loadSystem("SENSOR", "AIR_RDR")
                window.showSensorsWeaponsPage = true
            }
            onOpenScenariosRequested: scenarioBuilder.openDialog()
        }
    }

    // FULL-PAGE SENSORS & WEAPONS CONFIGURATOR
    SensorsWeaponsPage {
        id: swPage
        anchors.fill: parent
        visible: window.showSensorsWeaponsPage
        onBackRequested: window.showSensorsWeaponsPage = false
    }

    // MODALS
    OwnShipEditor {
        id: ownShipEditor
    }

    ScenarioBuilder {
        id: scenarioBuilder
    }
}
