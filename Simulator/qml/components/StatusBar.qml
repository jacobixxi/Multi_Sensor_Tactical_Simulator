import QtQuick 2.12
import QtQuick.Layouts 1.12
import "../styles"

Item {
    id: root
    property string cursorReadout: "---° / --.- NM"
    signal editOwnShipRequested()

    function pad3(n) {
        var s = String(Math.round(n) % 360)
        while (s.length < 3) s = "0" + s
        return s
    }

    function formatRangeVal(v) {
        if (Math.abs(v - Math.round(v)) < 0.001)
            return String(Math.round(v))
        return Number(v.toFixed(2)).toString()
    }

    // Top-Left Own Ship Card (click card to hook Own Ship; Edit button opens editor)
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 10
        width: Math.min(285, parent.width * 0.44)
        implicitHeight: ownCol.implicitHeight + 12
        color: Theme.surfaceLow
        border.width: 1
        border.color: simEngine.ownShipSelected ? Theme.primary : Theme.border
        radius: StyleConstants.radiusMd

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: simEngine.selectOwnShip()
            onDoubleClicked: simEngine.clearSelection()
        }

        ColumnLayout {
            id: ownCol
            anchors.fill: parent
            anchors.margins: 6
            spacing: 4

            RowLayout {
                Layout.fillWidth: true
                spacing: 6

                Rectangle {
                    width: 8
                    height: 8
                    radius: 4
                    color: Theme.primary
                }
                Text {
                    Layout.fillWidth: true
                    text: "OWN SHIP — " + ownShipModel.name
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeBody
                    font.bold: true
                    elide: Text.ElideRight
                }
                Rectangle {
                    width: editLbl.implicitWidth + 14
                    height: 20
                    radius: StyleConstants.radiusSm
                    color: Theme.surfaceHigh
                    border.width: 1
                    border.color: Theme.border
                    Text {
                        id: editLbl
                        anchors.centerIn: parent
                        text: "Edit"
                        color: Theme.primary
                        font.family: StyleConstants.fontSans
                        font.pixelSize: StyleConstants.fontSizeMicro
                        font.bold: true
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.editOwnShipRequested()
                    }
                }
            }

            GridLayout {
                Layout.fillWidth: true
                columns: 2
                columnSpacing: 10
                rowSpacing: 2

                Text {
                    text: "POS " + ownShipModel.formattedLatitude + " " + ownShipModel.formattedLongitude
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
                Text {
                    text: "UTC " + simClock.utcString
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                }
                Text {
                    text: "CRS " + root.pad3(ownShipModel.course) + "°"
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                }
                Text {
                    text: "SPD " + Number(ownShipModel.speed).toFixed(1) + " KT"
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeMicro
                }
            }
        }
    }

    // Top-Right Scale / Rings & Orientation Badge
    Rectangle {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 10
        implicitWidth: badgeRow.implicitWidth + 16
        implicitHeight: badgeRow.implicitHeight + 12
        color: Theme.surfaceLow
        border.width: 1
        border.color: Theme.border
        radius: StyleConstants.radiusMd

        RowLayout {
            id: badgeRow
            anchors.centerIn: parent
            spacing: 10

            Column {
                spacing: 1
                Text {
                    text: "SCALE / RINGS"
                    color: Theme.textSecondary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeMicro
                }
                Text {
                    text: root.formatRangeVal(simEngine.maxRangeNM) + " NM / " + root.formatRangeVal(simEngine.maxRangeNM / 4.0) + " NM"
                    color: Theme.textPrimary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeLabel
                }
            }

            Rectangle { width: 1; height: 24; color: Theme.border }

            Column {
                spacing: 1
                Text {
                    text: "ORIENTATION"
                    color: Theme.textSecondary
                    font.family: StyleConstants.fontSans
                    font.pixelSize: StyleConstants.fontSizeMicro
                }
                Text {
                    text: simEngine.northUp ? "NORTH-UP" : "HEAD-UP"
                    color: Theme.primary
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeLabel
                    font.bold: true
                }
            }
        }
    }

    // Bottom-Left Legend Strip
    Rectangle {
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.margins: 10
        implicitWidth: legendRow.implicitWidth + 16
        implicitHeight: 26
        color: Theme.surfaceLow
        border.width: 1
        border.color: Theme.border
        radius: StyleConstants.radiusMd

        Row {
            id: legendRow
            anchors.centerIn: parent
            spacing: 12

            Row {
                spacing: 4
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 8; height: 8; rotation: 45
                    color: "transparent"; border.width: 1.5; border.color: Theme.hostile
                }
                Text { text: "Hostile"; color: Theme.hostile; font.pixelSize: StyleConstants.fontSizeLabel }
            }
            Row {
                spacing: 4
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 8; height: 8; radius: 4
                    color: "transparent"; border.width: 1.5; border.color: Theme.friendly
                }
                Text { text: "Friendly"; color: Theme.friendly; font.pixelSize: StyleConstants.fontSizeLabel }
            }
            Row {
                spacing: 4
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 8; height: 8
                    color: "transparent"; border.width: 1.5; border.color: Theme.unknown
                }
                Text { text: "Unknown"; color: Theme.unknown; font.pixelSize: StyleConstants.fontSizeLabel }
            }
            Row {
                spacing: 4
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 8; height: 8
                    color: "transparent"; border.width: 1.5; border.color: Theme.neutral
                }
                Text { text: "Neutral"; color: Theme.neutral; font.pixelSize: StyleConstants.fontSizeLabel }
            }
        }
    }

    // Bottom-Right Cursor Bearing / Range Readout
    Rectangle {
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        anchors.margins: 10
        implicitWidth: curTxt.implicitWidth + 16
        implicitHeight: 26
        color: Theme.surfaceLow
        border.width: 1
        border.color: Theme.border
        radius: StyleConstants.radiusMd

        Text {
            id: curTxt
            anchors.centerIn: parent
            text: "CURSOR: " + root.cursorReadout
            color: Theme.textPrimary
            font.family: StyleConstants.fontMono
            font.pixelSize: StyleConstants.fontSizeLabel
        }
    }
}
