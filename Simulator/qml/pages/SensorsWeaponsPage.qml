import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

Item {
    id: root

    property string selectedKind: "SENSOR" // SENSOR or WEAPON
    property string selectedSystemId: "AIR_RDR"
    property var activeMap: ({})
    property string feedbackText: "READY FOR CONFIGURATION"
    property bool feedbackError: false

    signal backRequested()

    function loadSystem(kind, sysId) {
        selectedKind = kind
        selectedSystemId = sysId
        activeMap = (kind === "SENSOR") ? sensorModel.getSensorMap(sysId) : weaponModel.getWeaponMap(sysId)
        if (!activeMap || !activeMap.id) return

        modeCombo.model = activeMap.modeOptions || []
        var mIdx = modeCombo.model.indexOf(activeMap.operatingMode)
        modeCombo.currentIndex = mIdx >= 0 ? mIdx : 0

        rangeField.text = String(activeMap.maxRangeNM)
        intervalField.text = String(activeMap.updateIntervalMs)
        protocolField.text = activeMap.protocol || ""

        if (kind === "SENSOR") {
            freqCombo.model = activeMap.bandOptions || [activeMap.frequencyBand]
            var bIdx = freqCombo.model.indexOf(activeMap.frequencyBand)
            freqCombo.currentIndex = bIdx >= 0 ? bIdx : 0
            gainOrAmmoField.text = String(activeMap.gain)
            sensOrSafetyField.text = String(activeMap.sensitivity)
            prfField.text = String(activeMap.prfHz)
        } else {
            freqTextField.text = activeMap.frequencyCaliber || ""
            gainOrAmmoField.text = String(activeMap.ammoCount)
            var safOpts = ["ARMED", "SAFE / INHIBIT", "SIMULATION"]
            safetyCombo.currentIndex = Math.max(0, safOpts.indexOf(activeMap.safetyState))
        }
        feedbackText = "READY FOR CONFIGURATION"
        feedbackError = false
    }

    Component.onCompleted: loadSystem(selectedKind, selectedSystemId)

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Top Header Bar
        Rectangle {
            Layout.fillWidth: true
            height: 52
            color: Theme.surface
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                spacing: 10

                Rectangle { width: 10; height: 10; radius: 5; color: Theme.primary }
                Text {
                    text: "SENSORS & WEAPONS CONFIGURATION"
                    color: Theme.textPrimary
                    font.pixelSize: StyleConstants.fontSizeTitleLg
                    font.bold: true
                }
                Rectangle {
                    color: Theme.surfaceHigh; radius: StyleConstants.radiusSm
                    implicitWidth: sysBadge.implicitWidth + 14; implicitHeight: 22
                    Text {
                        id: sysBadge; anchors.centerIn: parent
                        text: ownShipModel.name + " COMBAT SYSTEM (SIMULATED)"
                        color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro
                    }
                }
                Item { Layout.fillWidth: true }
                Rectangle {
                    width: backTxt.implicitWidth + 20; height: 30; radius: StyleConstants.radiusSm
                    color: Theme.primary
                    Text { id: backTxt; anchors.centerIn: parent; text: "← Back to PPI Scope"; color: Theme.onPrimary; font.pixelSize: StyleConstants.fontSizeBody; font.bold: true }
                    MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: root.backRequested() }
                }
            }
            Rectangle { anchors.bottom: parent.bottom; anchors.left: parent.left; anchors.right: parent.right; height: 1; color: Theme.border }
        }

        // 20% Left Sidebar + 80% Right Configuration Panel
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // LEFT 20% SIDEBAR
            Rectangle {
                Layout.preferredWidth: parent.width * 0.20
                Layout.minimumWidth: 220
                Layout.fillHeight: true
                color: Theme.surfaceLow

                ScrollView {
                    anchors.fill: parent
                    anchors.margins: 8
                    clip: true
                    contentWidth: availableWidth

                    ColumnLayout {
                        width: parent.width
                        spacing: 12

                        // Sensors Heading + 7 Channels
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 4

                            RowLayout {
                                Layout.fillWidth: true
                                Text { text: "SENSORS"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true }
                                Item { Layout.fillWidth: true }
                                Text { text: String(sensorModel.count); color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel }
                            }

                            Repeater {
                                model: sensorModel
                                delegate: Rectangle {
                                    Layout.fillWidth: true
                                    height: 34
                                    radius: StyleConstants.radiusSm
                                    readonly property bool isSel: root.selectedKind === "SENSOR" && root.selectedSystemId === model.sensorId
                                    color: isSel ? Theme.surfaceHigh : Theme.surfaceLowest
                                    border.width: 1
                                    border.color: isSel ? Theme.primary : Theme.border

                                    RowLayout {
                                        anchors.fill: parent; anchors.leftMargin: 8; anchors.rightMargin: 8; spacing: 6
                                        Text { Layout.fillWidth: true; text: model.fullName; color: isSel ? Theme.textPrimary : Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                                        Rectangle { width: 8; height: 8; radius: 4; color: model.enabled ? Theme.primary : Theme.border }
                                    }
                                    MouseArea {
                                        anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                        onClicked: root.loadSystem("SENSOR", model.sensorId)
                                    }
                                }
                            }
                        }

                        // Weapons Heading + 5 Launchers
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 4

                            RowLayout {
                                Layout.fillWidth: true
                                Text { text: "WEAPONS (NON-OPERATIONAL SIM)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight; Layout.fillWidth: true }
                                Text { text: String(weaponModel.count); color: Theme.hostile; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel }
                            }

                            Repeater {
                                model: weaponModel
                                delegate: Rectangle {
                                    Layout.fillWidth: true
                                    height: 34
                                    radius: StyleConstants.radiusSm
                                    readonly property bool isSel: root.selectedKind === "WEAPON" && root.selectedSystemId === model.weaponId
                                    color: isSel ? Theme.surfaceHigh : Theme.surfaceLowest
                                    border.width: 1
                                    border.color: isSel ? Theme.hostile : Theme.border

                                    RowLayout {
                                        anchors.fill: parent; anchors.leftMargin: 8; anchors.rightMargin: 8; spacing: 6
                                        Text { Layout.fillWidth: true; text: model.fullName; color: isSel ? Theme.textPrimary : Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                                        Rectangle { width: 8; height: 8; radius: 4; color: model.enabled ? Theme.hostile : Theme.border }
                                    }
                                    MouseArea {
                                        anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                        onClicked: root.loadSystem("WEAPON", model.weaponId)
                                    }
                                }
                            }
                        }
                    }
                }

                Rectangle { anchors.right: parent.right; anchors.top: parent.top; anchors.bottom: parent.bottom; width: 1; color: Theme.border }
            }

            // RIGHT 80% CONFIGURATION PANEL
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: Theme.surfaceLowest

                ScrollView {
                    anchors.fill: parent
                    anchors.margins: 20
                    clip: true
                    contentWidth: availableWidth

                    ColumnLayout {
                        width: parent.width
                        spacing: 16

                        // Title + Enable/Disable Toggle
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 12

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 4
                                RowLayout {
                                    spacing: 8
                                    Rectangle {
                                        color: root.selectedKind === "WEAPON" ? Theme.hostileContainer : Theme.surfaceHigh
                                        radius: StyleConstants.radiusSm
                                        implicitWidth: kBadge.implicitWidth + 12; implicitHeight: 20
                                        Text {
                                            id: kBadge; anchors.centerIn: parent
                                            text: root.selectedKind
                                            color: root.selectedKind === "WEAPON" ? Theme.hostile : Theme.primary
                                            font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true
                                        }
                                    }
                                    Text {
                                        text: root.activeMap.fullName || ""
                                        color: Theme.textPrimary
                                        font.pixelSize: StyleConstants.fontSizeTitleLg
                                        font.bold: true
                                    }
                                }
                                Text {
                                    text: root.activeMap.description || ""
                                    color: Theme.textSecondary
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    wrapMode: Text.WordWrap
                                    Layout.fillWidth: true
                                }
                            }

                            Rectangle {
                                width: 128; height: 32; radius: StyleConstants.radiusSm
                                readonly property bool isOn: Boolean(root.activeMap.enabled)
                                color: isOn ? Theme.surfaceHigh : Theme.surface
                                border.width: 1
                                border.color: isOn ? Theme.primary : Theme.border
                                Text {
                                    anchors.centerIn: parent
                                    text: parent.isOn ? "ENABLED / ONLINE" : "DISABLED / OFFLINE"
                                    color: parent.isOn ? Theme.primary : Theme.textSecondary
                                    font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true
                                }
                                MouseArea {
                                    anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        var next = !Boolean(root.activeMap.enabled)
                                        if (root.selectedKind === "SENSOR") sensorModel.setSensorEnabled(root.selectedSystemId, next)
                                        else weaponModel.setWeaponEnabled(root.selectedSystemId, next)
                                        root.loadSystem(root.selectedKind, root.selectedSystemId)
                                    }
                                }
                            }
                        }

                        Rectangle { Layout.fillWidth: true; height: 1; color: Theme.border }

                        // Configuration Fields Grid
                        GridLayout {
                            Layout.fillWidth: true
                            columns: 2
                            columnSpacing: 14
                            rowSpacing: 12

                            // Operating Mode
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: "OPERATING MODE"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    ComboBox { id: modeCombo; Layout.fillWidth: true; implicitHeight: 30; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel }
                                }
                            }

                            // Range
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: "MAX RANGE (NM)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    TextField { id: rangeField; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                }
                            }

                            // Frequency / Band
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: root.selectedKind === "SENSOR" ? "FREQUENCY BAND" : "CALIBER / GUIDANCE BAND (SIM)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    ComboBox { id: freqCombo; visible: root.selectedKind === "SENSOR"; Layout.fillWidth: true; implicitHeight: 30; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel }
                                    TextField { id: freqTextField; visible: root.selectedKind === "WEAPON"; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                }
                            }

                            // Update Interval
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: "UPDATE INTERVAL (ms)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    TextField { id: intervalField; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                }
                            }

                            // Gain or Simulated Ammo
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: root.selectedKind === "SENSOR" ? "RECEIVER GAIN (%)" : "SIMULATED CAPACITY / AMMO"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    TextField { id: gainOrAmmoField; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                }
                            }

                            // Sensitivity or Safety State
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: root.selectedKind === "SENSOR" ? "SENSITIVITY (%)" : "SIMULATED INTERLOCK STATE"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    TextField { id: sensOrSafetyField; visible: root.selectedKind === "SENSOR"; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                    ComboBox { id: safetyCombo; visible: root.selectedKind === "WEAPON"; Layout.fillWidth: true; implicitHeight: 30; model: ["ARMED", "SAFE / INHIBIT", "SIMULATION"]; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel }
                                }
                            }

                            // PRF (Sensors) or Health Status
                            Rectangle {
                                visible: root.selectedKind === "SENSOR"
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: "PRF (Hz)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    TextField { id: prfField; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                }
                            }

                            // Communication Protocol
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: "COMMUNICATION PROTOCOL"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    TextField { id: protocolField; Layout.fillWidth: true; implicitHeight: 30; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } }
                                }
                            }

                            // Health Status Readout
                            Rectangle {
                                Layout.fillWidth: true; implicitHeight: 68; color: Theme.surfaceLow; border.width: 1; border.color: Theme.border; radius: StyleConstants.radiusMd
                                ColumnLayout {
                                    anchors.fill: parent; anchors.margins: 10; spacing: 4
                                    Text { text: "HEALTH STATUS"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                                    Text { text: root.activeMap.health || "NOMINAL"; color: root.activeMap.enabled ? Theme.primary : Theme.textSecondary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeBody; font.bold: true }
                                }
                            }
                        }

                        Rectangle { Layout.fillWidth: true; height: 1; color: Theme.border }

                        // Action Footer
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 10

                            Text {
                                Layout.fillWidth: true
                                text: root.feedbackText
                                color: root.feedbackError ? Theme.hostile : Theme.primary
                                font.family: StyleConstants.fontMono
                                font.pixelSize: StyleConstants.fontSizeLabel
                            }

                            Rectangle {
                                width: 120; height: 32; radius: StyleConstants.radiusSm
                                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                                Text { anchors.centerIn: parent; text: "Reset Defaults"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeBody }
                                MouseArea {
                                    anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        if (root.selectedKind === "SENSOR") configManager.resetSensorConfig(root.selectedSystemId)
                                        else configManager.resetWeaponConfig(root.selectedSystemId)
                                        root.loadSystem(root.selectedKind, root.selectedSystemId)
                                        root.feedbackText = "DEFAULTS RESTORED"
                                        root.feedbackError = false
                                    }
                                }
                            }

                            Rectangle {
                                width: 136; height: 32; radius: StyleConstants.radiusSm
                                color: Theme.primary
                                Text { anchors.centerIn: parent; text: "Apply Changes"; color: Theme.onPrimary; font.pixelSize: StyleConstants.fontSizeBody; font.bold: true }
                                MouseArea {
                                    anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        var err = ""
                                        if (root.selectedKind === "SENSOR") {
                                            err = configManager.applySensorConfig(root.selectedSystemId, {
                                                operatingMode: modeCombo.currentText,
                                                maxRangeNM: parseFloat(rangeField.text),
                                                frequencyBand: freqCombo.currentText,
                                                updateIntervalMs: parseInt(intervalField.text),
                                                gain: parseInt(gainOrAmmoField.text),
                                                sensitivity: parseInt(sensOrSafetyField.text),
                                                prfHz: parseInt(prfField.text),
                                                protocol: protocolField.text
                                            })
                                        } else {
                                            err = configManager.applyWeaponConfig(root.selectedSystemId, {
                                                operatingMode: modeCombo.currentText,
                                                maxRangeNM: parseFloat(rangeField.text),
                                                frequencyCaliber: freqTextField.text,
                                                updateIntervalMs: parseInt(intervalField.text),
                                                ammoCount: parseInt(gainOrAmmoField.text),
                                                safetyState: safetyCombo.currentText,
                                                protocol: protocolField.text
                                            })
                                        }
                                        if (err.length === 0) {
                                            root.loadSystem(root.selectedKind, root.selectedSystemId)
                                            root.feedbackText = "SAVED — " + (root.activeMap.shortName || root.selectedSystemId)
                                            root.feedbackError = false
                                        } else {
                                            root.feedbackText = err
                                            root.feedbackError = true
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
