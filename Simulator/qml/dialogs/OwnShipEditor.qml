import QtQuick 2.12
import QtQuick.Controls 2.5
import QtQuick.Layouts 1.12
import "../styles"

Item {
    id: root
    anchors.fill: parent
    visible: false
    z: 50

    property string errorText: ""

    function openDialog() {
        nameField.text = ownShipModel.name
        latField.text = ownShipModel.formattedLatitude
        lonField.text = ownShipModel.formattedLongitude
        crsField.text = String(Math.round(ownShipModel.course))
        spdField.text = Number(ownShipModel.speed).toFixed(1)
        hdgField.text = String(Math.round(ownShipModel.heading))
        dptField.text = ownShipModel.depth
        utcField.text = simClock.utcString
        errorText = ""
        visible = true
        nameField.forceActiveFocus()
    }

    function closeDialog() {
        visible = false
    }

    Rectangle {
        anchors.fill: parent
        color: "#99000000"
        MouseArea {
            anchors.fill: parent
            onClicked: root.closeDialog()
        }
    }

    Rectangle {
        anchors.centerIn: parent
        width: Math.min(520, parent.width - 32)
        implicitHeight: modalCol.implicitHeight + 2
        color: Theme.surface
        border.width: 1
        border.color: Theme.outlineStrong
        radius: StyleConstants.radiusMd

        MouseArea { anchors.fill: parent } // absorb clicks inside dialog

        ColumnLayout {
            id: modalCol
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
                        text: "OWN SHIP POSITION & DETAILS"
                        color: Theme.textPrimary
                        font.pixelSize: StyleConstants.fontSizeTitleSm
                        font.bold: true
                    }
                    Text {
                        text: "✕"
                        color: Theme.textSecondary
                        font.pixelSize: 14
                        MouseArea {
                            anchors.fill: parent
                            anchors.margins: -6
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.closeDialog()
                        }
                    }
                }
                Rectangle { anchors.bottom: parent.bottom; anchors.left: parent.left; anchors.right: parent.right; height: 1; color: Theme.border }
            }

            // Form Body
            ColumnLayout {
                Layout.fillWidth: true
                Layout.margins: 14
                spacing: 10

                Text {
                    visible: root.errorText.length > 0
                    Layout.fillWidth: true
                    text: root.errorText
                    color: Theme.hostile
                    font.family: StyleConstants.fontMono
                    font.pixelSize: StyleConstants.fontSizeLabel
                    wrapMode: Text.WordWrap
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: "VESSEL NAME / HULL ID"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    TextField {
                        id: nameField
                        Layout.fillWidth: true
                        implicitHeight: 30
                        color: Theme.textPrimary
                        font.family: StyleConstants.fontMono
                        font.pixelSize: StyleConstants.fontSizeBody
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: 10
                    rowSpacing: 8

                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "LATITUDE"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: latField; Layout.fillWidth: true; implicitHeight: 30
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "LONGITUDE"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: lonField; Layout.fillWidth: true; implicitHeight: 30
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "COURSE (0-359°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: crsField; Layout.fillWidth: true; implicitHeight: 30
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            validator: DoubleValidator { bottom: 0; top: 359.9 }
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "SPEED (0-80 KT)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: spdField; Layout.fillWidth: true; implicitHeight: 30
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            validator: DoubleValidator { bottom: 0; top: 80.0 }
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "HEADING (0-359°)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: hdgField; Layout.fillWidth: true; implicitHeight: 30
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            validator: DoubleValidator { bottom: 0; top: 359.9 }
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true; spacing: 3
                        Text { text: "DRAFT / DEPTH"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                        TextField {
                            id: dptField; Layout.fillWidth: true; implicitHeight: 30
                            color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                            background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                        }
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true; spacing: 3
                    Text { text: "UTC TIME (HH:MM:SSZ)"; color: Theme.textSecondary; font.pixelSize: StyleConstants.fontSizeMicro }
                    TextField {
                        id: utcField; Layout.fillWidth: true; implicitHeight: 30
                        color: Theme.textPrimary; font.family: StyleConstants.fontMono; font.pixelSize: StyleConstants.fontSizeLabel
                        background: Rectangle { color: Theme.surfaceLowest; border.color: Theme.border; radius: 2 }
                    }
                }

                // Footer Buttons
                RowLayout {
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    spacing: 8
                    Item { Layout.fillWidth: true }

                    Rectangle {
                        width: 82; height: 30; radius: StyleConstants.radiusSm
                        color: Theme.surfaceHigh; border.width: 1; border.color: Theme.border
                        Text { anchors.centerIn: parent; text: "Cancel"; color: Theme.textPrimary; font.pixelSize: StyleConstants.fontSizeLabel }
                        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: root.closeDialog() }
                    }

                    Rectangle {
                        width: 130; height: 30; radius: StyleConstants.radiusSm
                        color: Theme.primary
                        Text { anchors.centerIn: parent; text: "Update Own Ship"; color: Theme.onPrimary; font.pixelSize: StyleConstants.fontSizeLabel; font.bold: true }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                var crs = parseFloat(crsField.text)
                                var spd = parseFloat(spdField.text)
                                var hdg = parseFloat(hdgField.text)
                                if (isNaN(crs) || isNaN(spd) || isNaN(hdg)) {
                                    root.errorText = "Course, Speed, and Heading must be valid numbers."
                                    return
                                }
                                var err = simEngine.applyOwnShipEdit(
                                    nameField.text, latField.text, lonField.text,
                                    crs, spd, hdg, dptField.text, utcField.text
                                )
                                if (err.length === 0) {
                                    root.closeDialog()
                                } else {
                                    root.errorText = err
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
