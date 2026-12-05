import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

ScrollView {
    id: root
    clip: true
    contentWidth: availableWidth

    function pad3(n) {
        var s = String(Math.round(n) % 360)
        while (s.length < 3) s = "0" + s
        return s
    }

    ColumnLayout {
        width: root.availableWidth
        anchors.margins: 10
        spacing: 12

        Item { height: 2 }

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10

            Text {
                text: "SENSOR CHANNELS"
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeTitleSm
                font.bold: true
            }
            Item { Layout.fillWidth: true }
            Text {
                text: sensorModel.onlineCount + " / " + sensorModel.count + " ONLINE (SIM)"
                color: Theme.primary
                font.family: StyleConstants.fontMono
                font.pixelSize: StyleConstants.fontSizeLabel
            }
        }

        // 7 Sensor Channel Toggles (2-col grid; BRG_SNR spans full width)
        GridLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            columns: 2
            columnSpacing: 8
            rowSpacing: 8

            Repeater {
                model: sensorModel
                delegate: Rectangle {
                    Layout.fillWidth: true
                    Layout.columnSpan: model.sensorId === "BRG_SNR" ? 2 : 1
                    height: 34
                    radius: StyleConstants.radiusMd
                    readonly property color accentColor: model.isAcoustic ? Theme.neutral : Theme.primary
                    color: model.enabled ? Theme.surfaceHigh : Theme.surfaceLowest
                    border.width: 1
                    border.color: model.enabled ? accentColor : Theme.border
                    opacity: model.enabled ? 1.0 : 0.6

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 10
                        anchors.rightMargin: 10
                        spacing: 6

                        Text {
                            Layout.fillWidth: true
                            text: model.shortName
                            color: Theme.textPrimary
                            font.family: StyleConstants.fontSans
                            font.pixelSize: StyleConstants.fontSizeLabel
                            font.bold: model.enabled
                            elide: Text.ElideRight
                        }

                        Text {
                            text: Math.round(model.maxRangeNM) + "NM"
                            color: Theme.textSecondary
                            font.family: StyleConstants.fontMono
                            font.pixelSize: StyleConstants.fontSizeMicro
                        }

                        Rectangle {
                            width: 8
                            height: 8
                            radius: 4
                            color: model.enabled ? accentColor : Theme.border
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: sensorModel.toggleSensor(model.sensorId)
                    }
                }
            }
        }

        // Gain, Sea Clutter, Sonar Sensitivity & Sweep RPM Sliders
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: sliderGrid.implicitHeight + 20
            color: Theme.surface
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            GridLayout {
                id: sliderGrid
                anchors.fill: parent
                anchors.margins: 10
                columns: 2
                columnSpacing: 12
                rowSpacing: 10

                // Radar Gain
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    RowLayout {
                        Layout.fillWidth: true
                        Text { text: "RADAR GAIN"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                        Item { Layout.fillWidth: true }
                        Text { text: radarEngine.radarGain + "%"; color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                    }
                    Slider {
                        Layout.fillWidth: true
                        from: 0; to: 100; stepSize: 1
                        value: radarEngine.radarGain
                        onMoved: radarEngine.radarGain = Math.round(value)
                    }
                }

                // Sea Clutter
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    RowLayout {
                        Layout.fillWidth: true
                        Text { text: "SEA CLUTTER"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                        Item { Layout.fillWidth: true }
                        Text { text: radarEngine.seaClutter + "%"; color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                    }
                    Slider {
                        Layout.fillWidth: true
                        from: 0; to: 100; stepSize: 1
                        value: radarEngine.seaClutter
                        onMoved: radarEngine.seaClutter = Math.round(value)
                    }
                }

                // Sonar Sensitivity
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    RowLayout {
                        Layout.fillWidth: true
                        Text { text: "SONAR SENS"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                        Item { Layout.fillWidth: true }
                        Text { text: radarEngine.sonarSensitivity + "%"; color: Theme.neutral; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                    }
                    Slider {
                        Layout.fillWidth: true
                        from: 0; to: 100; stepSize: 1
                        value: radarEngine.sonarSensitivity
                        onMoved: radarEngine.sonarSensitivity = Math.round(value)
                    }
                }

                // Sweep RPM
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    RowLayout {
                        Layout.fillWidth: true
                        Text { text: "SWEEP RPM"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro; font.bold: true }
                        Item { Layout.fillWidth: true }
                        Text { text: String(Math.round(radarEngine.sweepRpm)); color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                    }
                    Slider {
                        Layout.fillWidth: true
                        from: 6; to: 48; stepSize: 2
                        value: radarEngine.sweepRpm
                        onMoved: radarEngine.sweepRpm = Math.round(value)
                    }
                }
            }
        }

        // AN/BRD-7 Bearing Plotter (LOB)
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: lobCol.implicitHeight + 20
            color: Theme.surface
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                id: lobCol
                anchors.fill: parent
                anchors.margins: 10
                spacing: 8

                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        text: "BEARING PLOTTER (AN/BRD-7 LOB)"
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontSans
                        font.pixelSize: StyleConstants.fontSizeTitleSm
                        font.bold: true
                    }
                    Item { Layout.fillWidth: true }
                    Text {
                        text: "Clear All"
                        color: Theme.hostile
                        font.pixelSize: StyleConstants.fontSizeLabel
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: simEngine.clearBearings()
                        }
                    }
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 3
                    columnSpacing: 6
                    rowSpacing: 4

                    Text { text: "BRG (°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "IFF / COLOR"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Text { text: "LABEL"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }

                    TextField {
                        id: brgDegField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        text: "112"
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        validator: DoubleValidator { bottom: 0; top: 359.9 }
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }

                    ComboBox {
                        id: brgAllCombo
                        Layout.fillWidth: true
                        implicitHeight: 28
                        model: ["UNKNOWN", "HOSTILE", "FRIENDLY", "NEUTRAL"]
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                    }

                    TextField {
                        id: brgLblField
                        Layout.fillWidth: true
                        implicitHeight: 28
                        placeholderText: "LOB-03"
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 28
                    radius: StyleConstants.radiusSm
                    color: Theme.primary
                    Text {
                        anchors.centerIn: parent
                        text: "Plot Bearing Line"
                        color: Theme.onPrimary
                        font.family: StyleConstants.fontSans
                        font.pixelSize: StyleConstants.fontSizeLabel
                        font.bold: true
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            var codes = ["UNK", "HST", "FRD", "NEU"]
                            var code = codes[brgAllCombo.currentIndex] || "UNK"
                            var deg = parseFloat(brgDegField.text)
                            if (isNaN(deg)) deg = 0
                            simEngine.plotBearing(deg, code, "", brgLblField.text)
                            brgLblField.text = ""
                        }
                    }
                }

                // Plotted Bearings List
                Column {
                    Layout.fillWidth: true
                    spacing: 4

                    Text {
                        visible: bearingModel.count === 0
                        text: "No manual bearing lines plotted."
                        color: Theme.textSecondary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeLabel
                    }

                    Repeater {
                        model: bearingModel
                        delegate: Rectangle {
                            width: parent.width
                            height: 26
                            readonly property bool isHooked: model.lobId === bearingModel.selectedBearingId
                            color: isHooked ? Theme.surfaceHigh : Theme.surfaceLowest
                            border.width: 1
                            border.color: isHooked ? Theme.primary : Theme.border
                            radius: StyleConstants.radiusSm

                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: simEngine.selectBearing(model.lobId)
                            }

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 8
                                anchors.rightMargin: 8

                                Text {
                                    Layout.fillWidth: true
                                    text: root.pad3(model.bearingDeg) + "° · " + model.label
                                    color: model.colorHex
                                    font.family: StyleConstants.fontMono
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    font.bold: parent.parent.isHooked
                                    elide: Text.ElideRight
                                }
                                Text {
                                    text: "Remove"
                                    color: Theme.hostile
                                    font.pixelSize: StyleConstants.fontSizeLabel
                                    MouseArea {
                                        anchors.fill: parent
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: simEngine.removeBearing(index)
                                    }
                                }
                            }
                        }
                    }
                }

                // Bearing Intersections Readout
                Text {
                    visible: bearingModel.intersections.length > 0
                    text: "Triangulation Fixes: " + bearingModel.intersections.length + " active"
                    color: Theme.unknown
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                }
            }
        }

        Item { height: 10 }
    }
}
