import QtQuick 2.12
import "../styles"

Item {
    id: root
    width: 64
    height: 64

    property string trackId: "0001"
    property string category: "SRF"
    property string allegiance: "UNK"
    property string status: "TRACKING"
    property real courseDeg: 0
    property real ownCourse: 0
    property bool northUp: true
    property bool selected: false
    property bool showLabel: true
    property real targetScale: 1.0

    signal clicked()
    signal doubleClicked()

    readonly property color symbolColor: Theme.scopeAllegianceColor(allegiance)
    opacity: status === "COASTING" ? 0.55 : 1.0

    onCategoryChanged: symbolCanvas.requestPaint()
    onAllegianceChanged: symbolCanvas.requestPaint()
    onSelectedChanged: symbolCanvas.requestPaint()
    onTargetScaleChanged: symbolCanvas.requestPaint()

    Connections {
        target: Theme
        onDarkModeChanged: symbolCanvas.requestPaint()
    }

    Canvas {
        id: symbolCanvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)
            var cx = width * 0.5
            var cy = height * 0.5
            var s = root.targetScale

            ctx.save()
            ctx.translate(cx, cy)
            ctx.scale(s, s)

            // Solid tactical badge + silhouette cutout from aegis_ppi_tactical_target_icon_set.html
            if (root.category === "AIR") {
                // Pointed shield badge
                ctx.fillStyle = root.symbolColor
                ctx.beginPath()
                ctx.moveTo(-9, 6)
                ctx.lineTo(-9, -1.5)
                ctx.lineTo(0, -10.5)
                ctx.lineTo(9, -1.5)
                ctx.lineTo(9, 6)
                ctx.closePath()
                ctx.fill()

                // Fighter silhouette cutout
                ctx.fillStyle = Theme.scopeBackground
                ctx.beginPath()
                ctx.moveTo(0, -5.5)
                ctx.lineTo(1.4, -1.5)
                ctx.lineTo(5.2, 1.2)
                ctx.lineTo(5.2, 2.6)
                ctx.lineTo(1.4, 1.6)
                ctx.lineTo(1.1, 3.8)
                ctx.lineTo(2.8, 4.8)
                ctx.lineTo(2.8, 5.6)
                ctx.lineTo(0, 4.9)
                ctx.lineTo(-2.8, 5.6)
                ctx.lineTo(-2.8, 4.8)
                ctx.lineTo(-1.1, 3.8)
                ctx.lineTo(-1.4, 1.6)
                ctx.lineTo(-5.2, 2.6)
                ctx.lineTo(-5.2, 1.2)
                ctx.lineTo(-1.4, -1.5)
                ctx.closePath()
                ctx.fill()
            } else if (root.category === "SUB") {
                // Inverted shield badge
                ctx.fillStyle = root.symbolColor
                ctx.beginPath()
                ctx.moveTo(-9.5, -5.5)
                ctx.lineTo(9.5, -5.5)
                ctx.lineTo(9.5, 0.5)
                ctx.lineTo(0, 10)
                ctx.lineTo(-9.5, 0.5)
                ctx.closePath()
                ctx.fill()

                // Submarine silhouette cutout
                ctx.fillStyle = Theme.scopeBackground
                ctx.beginPath()
                ctx.arc(-4, 0.25, 1.75, Math.PI * 0.5, Math.PI * 1.5, false)
                ctx.lineTo(-1.5, -1.5)
                ctx.lineTo(-1.2, -3.4)
                ctx.lineTo(1.2, -3.4)
                ctx.lineTo(1.5, -1.5)
                ctx.lineTo(4, -1.5)
                ctx.arc(4, 0.25, 1.75, -Math.PI * 0.5, Math.PI * 0.5, false)
                ctx.closePath()
                ctx.fill()
            } else {
                // SURFACE: Solid diamond badge
                ctx.fillStyle = root.symbolColor
                ctx.beginPath()
                ctx.moveTo(0, -10.5)
                ctx.lineTo(10.5, 0)
                ctx.lineTo(0, 10.5)
                ctx.lineTo(-10.5, 0)
                ctx.closePath()
                ctx.fill()

                // Ship silhouette cutout
                ctx.fillStyle = Theme.scopeBackground
                ctx.beginPath()
                ctx.moveTo(-6.2, 1)
                ctx.lineTo(-4.5, 3.4)
                ctx.lineTo(4.5, 3.4)
                ctx.lineTo(6.2, 1)
                ctx.lineTo(2.5, 1)
                ctx.lineTo(2, -1.2)
                ctx.lineTo(0.5, -1.2)
                ctx.lineTo(0.5, -2.8)
                ctx.lineTo(-0.8, -2.8)
                ctx.lineTo(-0.8, -1.2)
                ctx.lineTo(-2.4, -1.2)
                ctx.lineTo(-2.8, 1)
                ctx.closePath()
                ctx.fill()
            }

            // Hooked Reticle: Corner Brackets (#icon-hook-reticle)
            if (root.selected) {
                ctx.strokeStyle = Theme.scopeTickMajor
                ctx.lineWidth = 1.75
                ctx.lineCap = "square"
                ctx.beginPath()
                ctx.moveTo(-13, -7); ctx.lineTo(-13, -13); ctx.lineTo(-7, -13)
                ctx.moveTo(7, -13);  ctx.lineTo(13, -13);  ctx.lineTo(13, -7)
                ctx.moveTo(13, 7);   ctx.lineTo(13, 13);   ctx.lineTo(7, 13)
                ctx.moveTo(-7, 13);  ctx.lineTo(-13, 13);  ctx.lineTo(-13, 7)
                ctx.stroke()
            }

            ctx.restore()
        }
    }

    Text {
        visible: root.showLabel
        anchors.horizontalCenter: parent.horizontalCenter
        y: (parent.height * 0.5) + (15 * root.targetScale)
        text: root.trackId
        color: root.symbolColor
        font.family: StyleConstants.fontMono
        font.pixelSize: Math.max(9, Math.round(10.5 * root.targetScale))
        font.bold: true
    }

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
        onDoubleClicked: root.doubleClicked()
    }
}
