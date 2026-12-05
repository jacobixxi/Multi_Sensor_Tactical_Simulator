import QtQuick 2.12
import "../styles"

Item {
    id: root
    width: 160
    height: 160
    property real courseDeg: 0
    property real speedKnots: 0
    property real ownCourse: 0
    property bool northUp: true
    property real targetScale: 1.0
    property color vectorColor: Theme.scopeUnknown
    property bool visibleFlag: true

    visible: visibleFlag && speedKnots > 0

    onCourseDegChanged: canvas.requestPaint()
    onSpeedKnotsChanged: canvas.requestPaint()
    onOwnCourseChanged: canvas.requestPaint()
    onNorthUpChanged: canvas.requestPaint()
    onTargetScaleChanged: canvas.requestPaint()
    onVectorColorChanged: canvas.requestPaint()

    Canvas {
        id: canvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)
            if (root.speedKnots <= 0)
                return

            var cx = width * 0.5
            var cy = height * 0.5
            var brgOffset = root.northUp ? 0.0 : -root.ownCourse
            var rad = (root.courseDeg + brgOffset - 90.0) * Math.PI / 180.0
            var len = Math.min(48.0, Math.max(24.0, root.speedKnots * 0.9)) * root.targetScale

            ctx.save()
            ctx.strokeStyle = root.vectorColor
            ctx.lineWidth = 1.5
            ctx.lineCap = "round"
            ctx.beginPath()
            ctx.moveTo(cx, cy)
            ctx.lineTo(cx + Math.cos(rad) * len, cy + Math.sin(rad) * len)
            ctx.stroke()
            ctx.restore()
        }
    }
}
