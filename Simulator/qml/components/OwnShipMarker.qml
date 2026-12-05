import QtQuick 2.12
import "../styles"

Item {
    id: root
    width: 40
    height: 40
    property bool selected: false
    property real courseDeg: 0
    property bool northUp: true

    signal clicked()
    signal doubleClicked()

    onSelectedChanged: ownCanvas.requestPaint()
    onCourseDegChanged: ownCanvas.requestPaint()
    onNorthUpChanged: ownCanvas.requestPaint()

    Canvas {
        id: ownCanvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)
            var cx = width * 0.5
            var cy = height * 0.5

            ctx.save()
            ctx.translate(cx, cy)

            // Hooked corner brackets when Own Ship is hooked
            if (root.selected) {
                ctx.save()
                ctx.strokeStyle = Theme.scopeTickMajor
                ctx.lineWidth = 1.75
                ctx.lineCap = "square"
                ctx.beginPath()
                ctx.moveTo(-13, -7); ctx.lineTo(-13, -13); ctx.lineTo(-7, -13)
                ctx.moveTo(7, -13);  ctx.lineTo(13, -13);  ctx.lineTo(13, -7)
                ctx.moveTo(13, 7);   ctx.lineTo(13, 13);   ctx.lineTo(7, 13)
                ctx.moveTo(-7, 13);  ctx.lineTo(-13, 13);  ctx.lineTo(-13, 7)
                ctx.stroke()
                ctx.restore()
            }

            // Rotate bow tick to Own Ship course in North-Up, or 0 deg in Head-Up
            var dialDeg = root.northUp ? root.courseDeg : 0.0
            ctx.rotate(dialDeg * Math.PI / 180.0)

            // #icon-own-ship: Concentric beacon + bow tick
            ctx.fillStyle = "rgba(107, 216, 203, 0.14)"
            ctx.strokeStyle = Theme.scopePrimary
            ctx.lineWidth = 2
            ctx.beginPath()
            ctx.arc(0, 0, 8, 0, Math.PI * 2)
            ctx.fill()
            ctx.stroke()

            ctx.fillStyle = Theme.scopePrimary
            ctx.beginPath()
            ctx.arc(0, 0, 2.5, 0, Math.PI * 2)
            ctx.fill()

            ctx.lineCap = "round"
            ctx.beginPath()
            ctx.moveTo(0, -8)
            ctx.lineTo(0, -13)
            ctx.stroke()

            ctx.restore()
        }
    }

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
        onDoubleClicked: root.doubleClicked()
    }
}
