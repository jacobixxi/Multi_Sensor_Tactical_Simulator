import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"
import "../components"

Item {
    id: root

    signal editOwnShipRequested()

    function pad3(n) {
        var s = String(Math.round(n) % 360)
        while (s.length < 3) s = "0" + s
        return s
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        TargetDetails {
            Layout.fillWidth: true
            onEditOwnShipRequested: root.editOwnShipRequested()
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Text {
                text: "ACTIVE TRACKS"
                color: Theme.textPrimary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeTitleSm
                font.bold: true
            }

            Rectangle {
                color: Theme.surfaceHigh
                radius: StyleConstants.radiusSm
                implicitWidth: cntTxt.implicitWidth + 12
                implicitHeight: 20
                Text {
                    id: cntTxt
                    anchors.centerIn: parent
                    text: String(trackModel.visibleCount)
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: true
                }
            }

            Item { Layout.fillWidth: true }

            Text {
                text: "Click row to hook"
                color: Theme.textSecondary
                font.family: StyleConstants.fontSans
                font.pixelSize: StyleConstants.fontSizeLabel
            }
        }

        // Scrollable Fixed-Column Active Tracks Table
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: Theme.surfaceLowest
            border.width: 1
            border.color: Theme.border
            radius: StyleConstants.radiusMd
            clip: true

            ColumnLayout {
                anchors.fill: parent
                spacing: 0

                // Table Header
                Rectangle {
                    Layout.fillWidth: true
                    height: 26
                    color: Theme.surface
                    border.width: 0

                    Row {
                        anchors.fill: parent
                        anchors.leftMargin: 6
                        anchors.rightMargin: 12
                        readonly property real w: width

                        Text { width: parent.w * 0.14; height: 26; verticalAlignment: Text.AlignVCenter; text: "TRK"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                        Text { width: parent.w * 0.12; height: 26; verticalAlignment: Text.AlignVCenter; text: "ID";  color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                        Text { width: parent.w * 0.12; height: 26; verticalAlignment: Text.AlignVCenter; text: "CAT"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                        Text { width: parent.w * 0.14; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "BRG"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                        Text { width: parent.w * 0.15; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "RNG"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                        Text { width: parent.w * 0.14; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "SPD"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                        Text { width: parent.w * 0.19; height: 26; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: "CPA"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true; elide: Text.ElideRight }
                    }

                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.left: parent.left
                        anchors.right: parent.right
                        height: 1
                        color: Theme.border
                    }
                }

                ListView {
                    id: trackList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: trackModel
                    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                    delegate: Rectangle {
                        width: trackList.width
                        height: model.isVisible ? 28 : 0
                        visible: model.isVisible
                        readonly property bool isSel: model.trackId === trackModel.selectedTrackId
                        readonly property color allColor: Theme.allegianceColor(model.allegiance)
                        color: isSel ? Theme.surfaceHigh : (rowMouse.containsMouse ? Theme.surface : Theme.surfaceLowest)

                        Row {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 12
                            readonly property real w: width

                            Text { width: parent.w * 0.14; height: 28; verticalAlignment: Text.AlignVCenter; text: model.trackId; color: allColor; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                            Text { width: parent.w * 0.12; height: 28; verticalAlignment: Text.AlignVCenter; text: model.allegiance; color: allColor; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                            Text { width: parent.w * 0.12; height: 28; verticalAlignment: Text.AlignVCenter; text: model.category; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                            Text { width: parent.w * 0.14; height: 28; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: root.pad3(model.bearing) + "°"; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                            Text { width: parent.w * 0.15; height: 28; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: Number(model.range).toFixed(1); color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                            Text { width: parent.w * 0.14; height: 28; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: String(Math.round(model.speed)); color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                            Text { width: parent.w * 0.19; height: 28; verticalAlignment: Text.AlignVCenter; horizontalAlignment: Text.AlignRight; text: model.cpaText; color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel; elide: Text.ElideRight }
                        }

                        Rectangle {
                            anchors.bottom: parent.bottom
                            anchors.left: parent.left
                            anchors.right: parent.right
                            height: 1
                            color: Theme.border
                            opacity: 0.5
                        }

                        MouseArea {
                            id: rowMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: simEngine.selectTrack(model.trackId)
                            onDoubleClicked: simEngine.clearSelection()
                        }
                    }
                }
            }
        }
    }
}
