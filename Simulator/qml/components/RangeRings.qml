import QtQuick 2.12
import "../styles"

Item {
    id: root
    property real scopeRadius: 300
    property real maxRangeNM: 64
    property bool showRings: false
    property bool showGrid: false

    onScopeRadiusChanged: canvas.requestPaint()
    onMaxRangeNMChanged: canvas.requestPaint()
    onShowRingsChanged: canvas.requestPaint()
    onShowGridChanged: canvas.requestPaint()

    function formatRangeVal(v) {
        if (Math.abs(v - Math.round(v)) < 0.001)
            return String(Math.round(v))
        return Number(v.toFixed(2)).toString()
    }

    Canvas {
        id: canvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)
            var cx = width * 0.5
            var cy = height * 0.5
            var rMax = root.scopeRadius

            if (root.showGrid) {
                ctx.save()
                ctx.strokeStyle = Theme.scopeRing
                ctx.globalAlpha = 0.55
                ctx.lineWidth = 0.9
                if (ctx.setLineDash)
                    ctx.setLineDash([3, 5])
                for (var deg = 0; deg < 180; deg += 30) {
                    var rad = (deg - 90) * Math.PI / 180.0
                    var dx = Math.cos(rad) * (rMax - 17)
                    var dy = Math.sin(rad) * (rMax - 17)
                    ctx.beginPath()
                    ctx.moveTo(cx - dx, cy - dy)
                    ctx.lineTo(cx + dx, cy + dy)
                    ctx.stroke()
                }
                if (ctx.setLineDash)
                    ctx.setLineDash([])
                ctx.restore()
            }

            if (root.showRings) {
                ctx.save()
                var stepNM = root.maxRangeNM / 4.0
                for (var i = 1; i <= 4; ++i) {
                    var rr = rMax * (i / 4.0)
                    var isMinor = (i % 2 === 1)
                    ctx.strokeStyle = Theme.scopeRing
                    ctx.globalAlpha = isMinor ? 0.55 : 0.80
                    ctx.lineWidth = isMinor ? 0.9 : 1.15
                    if (ctx.setLineDash)
                        ctx.setLineDash(isMinor ? [4, 4] : [])

                    ctx.beginPath()
                    ctx.arc(cx, cy, rr, 0, Math.PI * 2)
                    ctx.stroke()

                    if (ctx.setLineDash)
                        ctx.setLineDash([])

                    var lbl = root.formatRangeVal(stepNM * i) + " NM"
                    var yPos = (i === 4) ? (cy - rr + 26) : (cy - rr - 4)
                    ctx.globalAlpha = 0.88
                    ctx.fillStyle = Theme.scopePrimary
                    ctx.font = "bold 10px monospace"
                    ctx.textAlign = "left"
                    ctx.fillText(lbl, cx + 8, yPos)
                }
                ctx.restore()
            }
        }
    }
}
