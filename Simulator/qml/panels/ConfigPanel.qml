import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

ScrollView {
    id: root
    clip: true
    contentWidth: availableWidth

    property string selectedSensorId: "AIR_RDR"
    property string feedbackText: "ACTIVE"

    function loadSensorIntoFields() {
        var m = sensorModel.getSensorMap(selectedSensorId)
        if (!m || !m.id) return
        prfField.text = String(m.prfHz)
        maxRngField.text = String(m.maxRangeNM)
        secStartField.text = String(Math.round(m.sectorStartDeg))
        secEndField.text = String(Math.round(m.sectorEndDeg))
        modeCombo.model = m.modeOptions
        var mIdx = m.modeOptions.indexOf(m.operatingMode)
        modeCombo.currentIndex = mIdx >= 0 ? mIdx : 0
        bandCombo.model = m.bandOptions
        var bIdx = m.bandOptions.indexOf(m.frequencyBand)
        bandCombo.currentIndex = bIdx >= 0 ? bIdx : 0
    }

    Component.onCompleted: loadSensorIntoFields()

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        Item { height: 2 }

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10

            Text {
                text: "SENSOR CONFIGURATION"
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeTitleSm
                font.bold: true
            }
            Item { Layout.fillWidth: true }
            Text {
                text: root.feedbackText
                color: Theme.primary
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeLabel
            }
        }

        // Sensor Parameters Card
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: cfgCol.implicitHeight + 20
            color: Theme.surface
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                id: cfgCol
                anchors.fill: parent
                anchors.margins: 10
                spacing: 8

                Text { text: "SENSOR SYSTEM"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                ComboBox {
                    id: sensorCombo
                    Layout.fillWidth: true
                    implicitHeight: 30
                    readonly property var sensorIds: ["AIR_RDR", "SURF_RDR", "HULL_SNR", "TOWED_SNR", "ESM", "LINK16", "BRG_SNR"]
                    model: [
                        "AN/SPY-1D — Air Search Radar",
                        "AN/SPS-67 — Surface Search Radar",
                        "AN/SQS-53C — Hull Mounted Sonar",
                        "AN/SQR-19 — Towed Array Sonar",
                        "AN/SLQ-32 — ESM / Passive EW",
                        "AIS / Link 16 — Tactical Data Link",
                        "AN/BRD-7 — Bearing / DF Sensor"
                    ]
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeLabel
                    onCurrentIndexChanged: {
                        if (currentIndex >= 0 && currentIndex < sensorIds.length) {
                            root.selectedSensorId = sensorIds[currentIndex]
                            root.loadSensorIntoFields()
                        }
                    }
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: 8
                    rowSpacing: 6

                    Text { text: "BAND / SPECTRUM"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "OPERATING MODE"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    ComboBox {
                        id: bandCombo
                        Layout.fillWidth: true
                        implicitHeight: 28
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeMicro
                    }
                    ComboBox {
                        id: modeCombo
                        Layout.fillWidth: true
                        implicitHeight: 28
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeMicro
                    }

                    Text { text: "PRF (Hz)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "MAX RANGE (NM)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    TextField {
                        id: prfField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        validator: IntValidator { bottom: 50; top: 20000 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                    TextField {
                        id: maxRngField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        validator: DoubleValidator { bottom: 0.5; top: 4096 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }

                    Text { text: "SECTOR START (°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "SECTOR END (°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    TextField {
                        id: secStartField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        validator: IntValidator { bottom: 0; top: 359 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                    TextField {
                        id: secEndField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        validator: IntValidator { bottom: 0; top: 360 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                }
            }
        }

        // Environment & Simulation Speed Card
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: envCol.implicitHeight + 20
            color: Theme.surface
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                id: envCol
                anchors.fill: parent
                anchors.margins: 10
                spacing: 8

                Text {
                    text: "ENVIRONMENT & SIMULATION SPEED"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeTitleSm
                    font.bold: true
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: 8
                    rowSpacing: 6

                    Text { text: "SOUND SPEED (m/s)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "DUCT LAYER"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    TextField {
                        id: svpField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        text: String(radarEngine.soundSpeedMs)
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        validator: IntValidator { bottom: 1450; top: 1560 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                    ComboBox {
                        id: ductCombo
                        Layout.fillWidth: true
                        implicitHeight: 28
                        model: ["SURFACE", "DEEP", "CZ"]
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                    }

                    Text { text: "SIM SPEED MULTIPLIER"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: simClock.speedMultiplier + "x"; color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; horizontalAlignment: Text.AlignRight; Layout.fillWidth: true }
                }

                Row {
                    Layout.fillWidth: true
                    spacing: 6
                    Repeater {
                        model: [0.5, 1, 2, 4, 8]
                        delegate: Rectangle {
                            width: 44
                            height: 24
                            radius: StyleConstants.radiusSm
                            readonly property bool active: Math.abs(simClock.speedMultiplier - modelData) < 0.01
                            color: active ? Theme.primary : Theme.surfaceLowest
                            border.width: 1
                            border.color: active ? Theme.primary : Theme.border
                            Text {
                                anchors.centerIn: parent
                                text: modelData + "x"
                                color: active ? Theme.onPrimary : Theme.textPrimary
                                font.family: StyleConstants.fontMono
                                font.pixelSize: StyleConstants.fontSizeMicro
                            }
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: simEngine.setSimSpeed(modelData)
                            }
                        }
                    }
                }
            }
        }

        // Apply & Reset Buttons
        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            spacing: 8

            Rectangle {
                Layout.fillWidth: true
                height: 30
                radius: StyleConstants.radiusSm
                color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Apply Config"
                    color: Theme.onPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeBody
                    font.bold: true
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        var cfg = {
                            operatingMode: modeCombo.currentText,
                            frequencyBand: bandCombo.currentText,
                            prfHz: parseInt(prfField.text) || 1250,
                            maxRangeNM: parseFloat(maxRngField.text) || 64,
                            sectorStartDeg: parseFloat(secStartField.text) || 0,
                            sectorEndDeg: parseFloat(secEndField.text) || 360
                        }
                        var err = configManager.applySensorConfig(root.selectedSensorId, cfg)
                        if (err.length === 0) {
                            radarEngine.prfHz = cfg.prfHz
                            radarEngine.soundSpeedMs = parseInt(svpField.text) || 1502
                            radarEngine.ductLayer = ductCombo.currentText
                            root.feedbackText = "APPLIED"
                        } else {
                            root.feedbackText = err
                        }
                    }
                }
            }

            Rectangle {
                Layout.preferredWidth: 90
                height: 30
                radius: StyleConstants.radiusSm
                color: Theme.surfaceHigh
                border.width: 1
                border.color: Theme.border
                Text {
                    anchors.centerIn: parent
                    text: "Reset"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeBody
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        configManager.resetSensorConfig(root.selectedSensorId)
                        root.loadSensorIntoFields()
                        radarEngine.soundSpeedMs = 1502
                        svpField.text = "1502"
                        root.feedbackText = "RESET"
                    }
                }
            }
        }

        Item { height: 10 }
    }
}
