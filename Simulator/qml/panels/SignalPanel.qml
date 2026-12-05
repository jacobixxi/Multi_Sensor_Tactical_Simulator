import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

ScrollView {
    id: root
    clip: true
    contentWidth: availableWidth

    Connections {
        target: radarEngine
        onDiagnosticsUpdated: {
            aScopeCanvas.requestPaint()
            sonarCanvas.requestPaint()
        }
    }

    ColumnLayout {
        width: root.availableWidth
        spacing: 10

        Item { height: 2 }

        // Header + Simulated vs Live Source Indicator
        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10

            Text {
                text: "RF, ACOUSTIC & COMM DIAGNOSTICS"
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeTitleSm
                font.bold: true
            }
            Item { Layout.fillWidth: true }
            Rectangle {
                color: networkManager.liveSourceActive ? Theme.neutralContainer : Theme.surfaceHigh
                radius: StyleConstants.radiusSm
                implicitWidth: srcBadge.implicitWidth + 10
                implicitHeight: 20
                Text {
                    id: srcBadge
                    anchors.centerIn: parent
                    text: networkManager.liveSourceActive ? "LIVE RX + SIM" : "SIMULATED"
                    color: networkManager.liveSourceActive ? Theme.neutral : Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                    font.bold: true
                }
            }
        }

        // A-Scope Echo Return Waveform
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: 118
            color: Theme.surfaceLowest
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 4

                RowLayout {
                    Layout.fillWidth: true
                    Text { text: "A-SCOPE ECHO RETURN (SIMULATED)"; color: Theme.textSecondary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                    Item { Layout.fillWidth: true }
                    Text { text: "SNR +" + radarEngine.snrDb.toFixed(1) + " dB"; color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                }

                Canvas {
                    id: aScopeCanvas
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onPaint: {
                        var ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)
                        var samples = radarEngine.aScopeSamples
                        if (!samples || samples.length < 2) return

                        ctx.save()
                        ctx.strokeStyle = Theme.border
                        ctx.lineWidth = 1
                        ctx.beginPath()
                        ctx.moveTo(0, height - 8)
                        ctx.lineTo(width, height - 8)
                        ctx.stroke()

                        ctx.strokeStyle = Theme.primary
                        ctx.lineWidth = 1.5
                        ctx.beginPath()
                        for (var i = 0; i < samples.length; ++i) {
                            var x = (i / (samples.length - 1)) * width
                            var y = (height - 8) - samples[i] * (height - 16)
                            if (i === 0) ctx.moveTo(x, y)
                            else ctx.lineTo(x, y)
                        }
                        ctx.stroke()
                        ctx.restore()
                    }
                }
            }
        }

        // Passive Sonar Spectrum
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: 96
            color: Theme.surfaceLowest
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 4

                RowLayout {
                    Layout.fillWidth: true
                    Text { text: "PASSIVE SONAR SPECTRUM (SIMULATED)"; color: Theme.textSecondary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                    Item { Layout.fillWidth: true }
                    Text { text: "1.2 - 8.4 kHz"; color: Theme.neutral; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                }

                Canvas {
                    id: sonarCanvas
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onPaint: {
                        var ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)
                        var samples = radarEngine.sonarSpectrumSamples
                        if (!samples || samples.length < 2) return

                        ctx.save()
                        ctx.strokeStyle = Theme.neutral
                        ctx.lineWidth = 1.5
                        ctx.beginPath()
                        for (var i = 0; i < samples.length; ++i) {
                            var x = (i / (samples.length - 1)) * width
                            var y = (height - 6) - samples[i] * (height - 12)
                            if (i === 0) ctx.moveTo(x, y)
                            else ctx.lineTo(x, y)
                        }
                        ctx.stroke()
                        ctx.restore()
                    }
                }
            }
        }

        // Signal & Comm Telemetry Metrics Grid
        GridLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            columns: 2
            columnSpacing: 8
            rowSpacing: 6

            Repeater {
                model: [
                    { k: "SIGNAL STRENGTH (SIM)", v: radarEngine.signalStrengthDbm.toFixed(1) + " dBm" },
                    { k: "NOISE FLOOR (SIM)", v: radarEngine.noiseFloorDbm.toFixed(1) + " dBm" },
                    { k: "CLUTTER LEVEL (SIM)", v: radarEngine.clutterLevelPct + "% (" + radarEngine.seaStateLabel + ")" },
                    { k: "SENSOR GAIN (SIM)", v: radarEngine.radarGain + "% / SNR " + radarEngine.detectionQualityPct + "%" },
                    { k: "PRF / PULSE WIDTH", v: radarEngine.prfHz + " Hz · " + radarEngine.pulseWidthUs.toFixed(1) + " µs" },
                    { k: "SENSOR HEALTH", v: sensorModel.onlineCount + "/" + sensorModel.count + " NOMINAL" },
                    { k: "COMM LATENCY", v: networkManager.latencyMs.toFixed(1) + " ms (" + (networkManager.liveSourceActive ? "NET" : "SIM") + ")" },
                    { k: "PKT RX / DROPPED", v: networkManager.packetCount + " OK / " + networkManager.droppedPacketCount + " DROP" }
                ]
                delegate: Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 42
                    color: Theme.surface
                    border.width: 1
                    border.color: Theme.border
                    radius: StyleConstants.radiusSm

                    Column {
                        anchors.fill: parent
                        anchors.margins: 6
                        spacing: 2
                        Text { text: modelData.k; color: Theme.textSecondary; font.family: StyleConstants.fontMono; font.pixelSize: 9; elide: Text.ElideRight; width: parent.width }
                        Text { text: modelData.v; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight; width: parent.width }
                    }
                }
            }
        }

        // Network Transport & Protocol Adapter Controls
        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 10
            Layout.rightMargin: 10
            implicitHeight: netCol.implicitHeight + 16
            color: Theme.surface
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd

            ColumnLayout {
                id: netCol
                anchors.fill: parent
                anchors.margins: 8
                spacing: 6

                RowLayout {
                    Layout.fillWidth: true
                    Text { text: "PROTOCOL & TRANSPORT ADAPTERS"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true }
                    Item { Layout.fillWidth: true }
                    Text { text: protocolManager.lastDecodeStatus; color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: 9; elide: Text.ElideRight; Layout.maximumWidth: 160 }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 6

                    Rectangle {
                        Layout.fillWidth: true
                        height: 26
                        radius: StyleConstants.radiusSm
                        color: networkManager.udpListening ? Theme.primary : Theme.surfaceLowest
                        border.width: 1
                        border.color: Theme.primary
                        Text {
                            anchors.centerIn: parent
                            text: networkManager.udpListening ? ("UDP :" + networkManager.udpPort + " ON") : "Start UDP :5010"
                            color: networkManager.udpListening ? Theme.onPrimary : Theme.primary
                            font.family: StyleConstants.fontMono
                            font.pixelSize: StyleConstants.fontSizeMicro
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                if (networkManager.udpListening) networkManager.stopUdp()
                                else networkManager.startUdp(5010)
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 26
                        radius: StyleConstants.radiusSm
                        color: networkManager.tcpServerListening ? Theme.primary : Theme.surfaceLowest
                        border.width: 1
                        border.color: Theme.border
                        Text {
                            anchors.centerIn: parent
                            text: networkManager.tcpServerListening ? ("TCP :" + networkManager.tcpPort + " ON") : "Start TCP :5015"
                            color: networkManager.tcpServerListening ? Theme.onPrimary : Theme.textPrimary
                            font.family: StyleConstants.fontMono
                            font.pixelSize: StyleConstants.fontSizeMicro
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                if (networkManager.tcpServerListening) networkManager.stopTcpServer()
                                else networkManager.startTcpServer(5015)
                            }
                        }
                    }
                }

                // Synthetic Packet Test Buttons (ASTERIX, NMEA, Custom Binary, Fault)
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    Repeater {
                        model: [
                            { label: "TX ASTERIX", proto: "ASTERIX" },
                            { label: "TX NMEA", proto: "NMEA" },
                            { label: "TX BIN", proto: "BINARY" },
                            { label: "FAULT PKT", proto: "FAULT" }
                        ]
                        delegate: Rectangle {
                            Layout.fillWidth: true
                            height: 24
                            radius: StyleConstants.radiusSm
                            color: Theme.surfaceLowest
                            border.width: 1
                            border.color: modelData.proto === "FAULT" ? Theme.hostile : Theme.border
                            Text {
                                anchors.centerIn: parent
                                text: modelData.label
                                color: modelData.proto === "FAULT" ? Theme.hostile : Theme.textPrimary
                                font.family: StyleConstants.fontMono
                                font.pixelSize: 9
                            }
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: {
                                    if (modelData.proto === "FAULT") protocolManager.injectMalformedTestPacket()
                                    else protocolManager.injectSyntheticPacket(modelData.proto)
                                }
                            }
                        }
                    }
                }

                // Recent Protocol Log
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 74
                    color: Theme.surfaceLowest
                    border.width: 1
                    border.color: Theme.border
                    radius: StyleConstants.radiusSm
                    clip: true

                    ListView {
                        anchors.fill: parent
                        anchors.margins: 4
                        model: protocolManager.protocolLog
                        delegate: Text {
                            width: ListView.view.width
                            text: modelData
                            color: Theme.textSecondary
                            font.family: StyleConstants.fontMono
                            font.pixelSize: 9
                            elide: Text.ElideRight
                        }
                    }
                }
            }
        }

        Item { height: 10 }
    }
}
