import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

Item {
    id: root
    anchors.fill: parent
    visible: false
    z: 50

    property var draftTracks: []
    property int editingIndex: -1
    property string statusFeedback: ""

    readonly property var sensorIds: ["SURF_RDR", "AIR_RDR", "HULL_SNR", "TOWED_SNR", "ESM", "LINK16", "BRG_SNR"]
    readonly property var sensorLabels: ["SURF RDR", "AIR RDR", "HULL SONAR", "TOWED SONAR", "ESM", "LINK 16", "BEARING SENSOR"]
    readonly property var catCodes: ["SRF", "AIR", "SUB"]
    readonly property var allCodes: ["HST", "FRD", "NEU", "UNK"]
    readonly property var behaviorCodes: ["AUTO", "ATTACK", "ESCAPE", "ANOMALY", "PATROL", "MANUAL"]

    function pad4(n) {
        var s = String(n)
        while (s.length < 4) s = "0" + s
        return s
    }

    function openDialog() {
        if (draftTracks.length === 0) {
            draftTracks = simEngine.exportActiveTracksForBuilder()
        }
        editingIndex = -1
        trkIdField.text = pad4(draftTracks.length + 1)
        statusFeedback = ""
        visible = true
        scnNameField.forceActiveFocus()
    }

    function closeDialog() {
        visible = false
    }

    function loadRowForEdit(idx) {
        if (idx < 0 || idx >= draftTracks.length) return
        var t = draftTracks[idx]
        editingIndex = idx
        trkIdField.text = t.trackId
        catCombo.currentIndex = Math.max(0, catCodes.indexOf(t.category))
        allCombo.currentIndex = Math.max(0, allCodes.indexOf(t.allegiance))
        clsField.text = t.classification
        snrCombo.currentIndex = Math.max(0, sensorIds.indexOf(t.sensorId))
        brgField.text = String(Math.round(t.bearing))
        rngField.text = String(Number(t.range).toFixed(1))
        crsField.text = String(Math.round(t.course))
        spdField.text = String(Math.round(t.speed))
        altField.text = String(Math.round(t.altitudeMeters || 0))
        qualField.text = String(t.quality || 90)
        behCombo.currentIndex = Math.max(0, behaviorCodes.indexOf(t.behaviorMode || "AUTO"))
    }

    function addOrUpdateDraftTrack() {
        var cat = catCodes[catCombo.currentIndex] || "SRF"
        var all = allCodes[allCombo.currentIndex] || "HST"
        var sId = sensorIds[snrCombo.currentIndex] || "SURF_RDR"
        var sLbl = sensorLabels[snrCombo.currentIndex] || sId
        var entry = {
            trackId: trkIdField.text.trim() || pad4(draftTracks.length + 1),
            category: cat,
            allegiance: all,
            classification: clsField.text.trim() || "Tactical Contact",
            sensorId: sId,
            sensorSource: sLbl,
            bearing: ((parseFloat(brgField.text) || 0) % 360 + 360) % 360,
            range: Math.max(0.5, parseFloat(rngField.text) || 20),
            course: ((parseFloat(crsField.text) || 0) % 360 + 360) % 360,
            speed: Math.max(0, parseFloat(spdField.text) || 0),
            altitudeMeters: parseFloat(altField.text) || 0,
            quality: Math.min(100, Math.max(1, parseInt(qualField.text) || 90)),
            behaviorMode: behaviorCodes[behCombo.currentIndex] || "AUTO"
        }

        var copy = draftTracks.slice()
        if (editingIndex >= 0 && editingIndex < copy.length) {
            copy[editingIndex] = entry
            editingIndex = -1
        } else {
            copy.push(entry)
        }
        draftTracks = copy
        trkIdField.text = pad4(draftTracks.length + 1)
    }

    Rectangle {
        anchors.fill: parent
        color: "#99000000"
        MouseArea { anchors.fill: parent; onClicked: root.closeDialog() }
    }

    Rectangle {
        anchors.centerIn: parent
        width: Math.min(920, parent.width - 36)
        height: Math.min(680, parent.height - 36)
        color: Theme.surface
        border.width: 1
        border.color: Theme.outlineStrong
        radius: StyleConstants.radiusMd

        MouseArea { anchors.fill: parent }

        ColumnLayout {
            anchors.fill: parent
            spacing: 0

            // Header
            Rectangle {
                Layout.fillWidth: true
                height: 38
                color: Theme.surfaceLow
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    Rectangle { width: 8; height: 8; radius: 4; color: Theme.primary }
                    Text {
                        Layout.fillWidth: true
                        text: "SCENARIO BUILDER & TRACK CONFIGURATOR"
                        color: Theme.textPrimary
                        font.pixelSize: StyleConstants.fontSizeTitleSm
                        font.bold: true
                    }
                    Text {
                        text: "✕"
                        color: Theme.textSecondary
                        font.pixelSize: 14
                        MouseArea { anchors.fill: parent; anchors.margins: -6; cursorShape: Qt.PointingHandCursor; onClicked: root.closeDialog() }
                    }
                }
                Rectangle { anchors.bottom: parent.bottom; anchors.left: parent.left; anchors.right: parent.right; height: 1; color: Theme.border }
            }

            // Content Body
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: 12
                spacing: 10

                // Metadata
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 10
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "SCENARIO NAME"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: scnNameField; Layout.fillWidth: true; implicitHeight: 28; text: "Custom Scenario 01"
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "DESCRIPTION / NOTES"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: scnDescField; Layout.fillWidth: true; implicitHeight: 28; text: "Multi-domain radar + sonar exercise"
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                }

                // Add / Edit Track Form
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: formCol.implicitHeight + 16
                    color: Theme.surfaceLow
                    border.width: 1
                    border.color: Theme.border
                    radius: StyleConstants.radiusMd

                    ColumnLayout {
                        id: formCol
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 8

                        RowLayout {
                            Layout.fillWidth: true
                            Text {
                                text: root.editingIndex >= 0 ? ("EDIT TRACK #" + (root.editingIndex + 1)) : "ADD TRACK PARAMETERS"
                                color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true
                            }
                            Item { Layout.fillWidth: true }
                            Rectangle {
                                width: impTxt.implicitWidth + 14; height: 22; radius: StyleConstants.radiusSm
                                color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                                Text { id: impTxt; anchors.centerIn: parent; text: "Import Active PPI Tracks"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeMicro }
                                MouseArea {
                                    anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        root.draftTracks = simEngine.exportActiveTracksForBuilder()
                                        root.editingIndex = -1
                                    }
                                }
                            }
                        }

                        GridLayout {
                            Layout.fillWidth: true
                            columns: 6
                            columnSpacing: 8
                            rowSpacing: 6

                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "TRK ID"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: trkIdField; Layout.fillWidth: true; implicitHeight: 26; text: "0001"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "CATEGORY"; color: Theme.textSecondary; font.pixelSize: 9 } ComboBox { id: catCombo; Layout.fillWidth: true; implicitHeight: 26; model: ["SRF", "AIR", "SUB"]; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "ALLEGIANCE"; color: Theme.textSecondary; font.pixelSize: 9 } ComboBox { id: allCombo; Layout.fillWidth: true; implicitHeight: 26; model: ["HOSTILE", "FRIENDLY", "NEUTRAL", "UNKNOWN"]; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "CLASS / TYPE"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: clsField; Layout.fillWidth: true; implicitHeight: 26; text: "Frigate (FFG)"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "SENSOR"; color: Theme.textSecondary; font.pixelSize: 9 } ComboBox { id: snrCombo; Layout.fillWidth: true; implicitHeight: 26; model: root.sensorLabels; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "ALT/DPT (m)"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: altField; Layout.fillWidth: true; implicitHeight: 26; text: "0"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }

                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "BEARING (°)"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: brgField; Layout.fillWidth: true; implicitHeight: 26; text: "120"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "RANGE (NM)"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: rngField; Layout.fillWidth: true; implicitHeight: 26; text: "42"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "COURSE (°)"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: crsField; Layout.fillWidth: true; implicitHeight: 26; text: "270"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "SPEED (KT)"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: spdField; Layout.fillWidth: true; implicitHeight: 26; text: "22"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "QUALITY (%)"; color: Theme.textSecondary; font.pixelSize: 9 } TextField { id: qualField; Layout.fillWidth: true; implicitHeight: 26; text: "94"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro; background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 } } }
                            ColumnLayout { Layout.fillWidth: true; spacing: 2; Text { text: "BEHAVIOR"; color: Theme.textSecondary; font.pixelSize: 9 } ComboBox { id: behCombo; Layout.fillWidth: true; implicitHeight: 26; model: root.behaviorCodes; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro } }
                            Rectangle {
                                Layout.columnSpan: 6
                                Layout.fillWidth: true
                                height: 26
                                radius: StyleConstants.radiusSm
                                color: Theme.surfaceHigh
                                border.width: 1
                                border.color: Theme.primary
                                Text {
                                    anchors.centerIn: parent
                                    text: root.editingIndex >= 0 ? "Update Track" : "+ Add Track"
                                    color: Theme.primary
                                    font.pixelSize: StyleConstants.fontSizeMicro
                                    font.bold: true
                                }
                                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: root.addOrUpdateDraftTrack() }
                            }
                        }
                    }
                }

                // Draft Tracks Table
                RowLayout {
                    Layout.fillWidth: true
                    Text { text: "SCENARIO TRACKS (Click row to edit)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    Item { Layout.fillWidth: true }
                    Text { text: root.draftTracks.length + " Tracks"; color: Theme.primary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeMicro }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: Theme.surfaceLowest
                    border.width: 1
                    border.color: Theme.border
                    radius: StyleConstants.radiusSm
                    clip: true

                    ColumnLayout {
                        anchors.fill: parent
                        spacing: 0

                        Rectangle {
                            Layout.fillWidth: true; height: 24; color: Theme.surface
                            Row {
                                anchors.fill: parent; anchors.leftMargin: 8; anchors.rightMargin: 8
                                readonly property real w: width
                                Text { width: parent.w * 0.08; height: 24; verticalAlignment: Text.AlignVCenter; text: "TRK"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.08; height: 24; verticalAlignment: Text.AlignVCenter; text: "ID";  color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.07; height: 24; verticalAlignment: Text.AlignVCenter; text: "CAT"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.22; height: 24; verticalAlignment: Text.AlignVCenter; text: "CLASS"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.14; height: 24; verticalAlignment: Text.AlignVCenter; text: "SENSOR"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.08; height: 24; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "BRG"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.08; height: 24; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "RNG"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.08; height: 24; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "CRS"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.08; height: 24; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "SPD"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                                Text { width: parent.w * 0.09; height: 24; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "ACT"; color: Theme.textSecondary; font.pixelSize: 10; font.bold: true }
                            }
                        }

                        ListView {
                            id: draftList
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true
                            model: root.draftTracks
                            ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                            delegate: Rectangle {
                                width: draftList.width
                                height: 26
                                color: index === root.editingIndex ? Theme.surfaceHigh : Theme.surfaceLowest
                                readonly property color allColor: Theme.allegianceColor(modelData.allegiance)

                                Row {
                                    anchors.fill: parent; anchors.leftMargin: 8; anchors.rightMargin: 8
                                    readonly property real w: width
                                    Text { width: parent.w * 0.08; height: 26; verticalAlignment: Text.AlignVCenter; text: modelData.trackId; color: allColor; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Text { width: parent.w * 0.08; height: 26; verticalAlignment: Text.AlignVCenter; text: modelData.allegiance; color: allColor; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Text { width: parent.w * 0.07; height: 26; verticalAlignment: Text.AlignVCenter; text: modelData.category; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Text { width: parent.w * 0.22; height: 26; verticalAlignment: Text.AlignVCenter; text: modelData.classification; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10; elide: Text.ElideRight }
                                    Text { width: parent.w * 0.14; height: 26; verticalAlignment: Text.AlignVCenter; text: modelData.sensorSource; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10; elide: Text.ElideRight }
                                    Text { width: parent.w * 0.08; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: Math.round(modelData.bearing) + "°"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Text { width: parent.w * 0.08; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: Number(modelData.range).toFixed(1); color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Text { width: parent.w * 0.08; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: Math.round(modelData.course) + "°"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Text { width: parent.w * 0.08; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: String(Math.round(modelData.speed)); color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: 10 }
                                    Item {
                                        width: parent.w * 0.09; height: 26
                                        Text {
                                            anchors.right: parent.right; anchors.verticalCenter: parent.verticalCenter
                                            text: "Remove"; color: Theme.hostile; font.pixelSize: 10
                                            MouseArea {
                                                anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                                onClicked: {
                                                    var copy = root.draftTracks.slice()
                                                    copy.splice(index, 1)
                                                    root.draftTracks = copy
                                                    root.editingIndex = -1
                                                }
                                            }
                                        }
                                    }
                                }

                                MouseArea {
                                    anchors.fill: parent
                                    anchors.rightMargin: width * 0.09
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: root.loadRowForEdit(index)
                                }

                                Rectangle { anchors.bottom: parent.bottom; anchors.left: parent.left; anchors.right: parent.right; height: 1; color: Theme.border; opacity: 0.4 }
                            }
                        }
                    }
                }
            }

            // Footer
            Rectangle {
                Layout.fillWidth: true
                height: 44
                color: Theme.surfaceLow
                Rectangle { anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right; height: 1; color: Theme.border }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    spacing: 8

                    Rectangle {
                        width: 78; height: 28; radius: StyleConstants.radiusSm
                        color: Theme.surfaceLowest; border.width: 1; border.color: Theme.border
                        Text { anchors.centerIn: parent; text: "Clear List"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel }
                        MouseArea {
                            anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                            onClicked: { root.draftTracks = []; root.editingIndex = -1; trkIdField.text = "0001" }
                        }
                    }

                    Text {
                        Layout.fillWidth: true
                        text: root.statusFeedback
                        color: Theme.primary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeMicro
                        elide: Text.ElideRight
                    }

                    Rectangle {
                        width: 72; height: 28; radius: StyleConstants.radiusSm
                        color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                        Text { anchors.centerIn: parent; text: "Cancel"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeLabel }
                        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: root.closeDialog() }
                    }
                    Rectangle {
                        width: 108; height: 28; radius: StyleConstants.radiusSm
                        color: Theme.surfaceHigh; border.width: 1; border.color: Theme.primary
                        Text { anchors.centerIn: parent; text: "Save Scenario"; color: Theme.primary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true }
                        MouseArea {
                            anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                var err = simEngine.saveScenario(scnNameField.text, scnDescField.text, root.draftTracks, false)
                                root.statusFeedback = err.length === 0 ? "SAVED TO DISK (JSON)" : err
                            }
                        }
                    }
                    Rectangle {
                        width: 138; height: 28; radius: StyleConstants.radiusSm
                        color: Theme.primary
                        Text { anchors.centerIn: parent; text: "Save & Load to PPI"; color: Theme.onPrimary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true }
                        MouseArea {
                            anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                var err = simEngine.saveScenario(scnNameField.text, scnDescField.text, root.draftTracks, true)
                                if (err.length === 0) root.closeDialog()
                                else root.statusFeedback = err
                            }
                        }
                    }
                }
            }
        }
    }
}
