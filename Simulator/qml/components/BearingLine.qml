import QtQuick 2.12
import "../styles"

Item {
    id: root
    property real originX: 0
    property real originY: 0
    property real centerX: 0
    property real centerY: 0
    property real scopeRadius: 300
    property real bearingDeg: 0
    property real ownCourse: 0
    property bool northUp: true
    property string allegiance: "UNK"
    property string customColorHex: ""
    property string labelText: ""
    property bool showLabel: true
    property bool selected: false
    property bool hovered: false

    readonly property color lineColor: customColorHex.length > 0 ? customColorHex : Theme.scopeAllegianceColor(allegiance)

    onOriginXChanged: canvas.requestPaint()
    onOriginYChanged: canvas.requestPaint()
    onScopeRadiusChanged: canvas.requestPaint()
    onBearingDegChanged: canvas.requestPaint()
    onOwnCourseChanged: canvas.requestPaint()
    onNorthUpChanged: canvas.requestPaint()
    onAllegianceChanged: canvas.requestPaint()
    onCustomColorHexChanged: canvas.requestPaint()
    onLabelTextChanged: canvas.requestPaint()
    onShowLabelChanged: canvas.requestPaint()
    onSelectedChanged: canvas.requestPaint()
    onHoveredChanged: canvas.requestPaint()

    Canvas {
        id: canvas
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)

            var brgOffset = root.northUp ? 0.0 : -root.ownCourse
            var rad = (root.bearingDeg + brgOffset - 90.0) * Math.PI / 180.0
            var endX = root.originX + Math.cos(rad) * (root.scopeRadius * 2.2)
            var endY = root.originY + Math.sin(rad) * (root.scopeRadius * 2.2)

            ctx.save()
            ctx.beginPath()
            ctx.arc(root.centerX, root.centerY, root.scopeRadius - 1, 0, Math.PI * 2)
            ctx.clip()

            // Selection glow/backdrop ray
            if (root.selected) {
                ctx.save()
                ctx.strokeStyle = Theme.scopeTickMajor
                ctx.lineWidth = 4.5
                ctx.globalAlpha = 0.25
                ctx.beginPath()
                ctx.moveTo(root.originX, root.originY)
                ctx.lineTo(endX, endY)
                ctx.stroke()
                ctx.restore()
            }

            ctx.save()
            ctx.strokeStyle = root.lineColor
            ctx.lineWidth = root.selected ? 2.4 : (root.hovered ? 2.0 : 1.25)
            ctx.globalAlpha = (root.selected || root.hovered) ? 1.0 : 0.85
            if (ctx.setLineDash)
                ctx.setLineDash(root.selected ? [8, 3] : [6, 4])
            ctx.beginPath()
            ctx.moveTo(root.originX, root.originY)
            ctx.lineTo(endX, endY)
            ctx.stroke()

            if (ctx.setLineDash)
                ctx.setLineDash([])

            // Rim marker dot (with selection ring when hooked)
            var rimX = root.centerX + Math.cos(rad) * (root.scopeRadius - 4)
            var rimY = root.centerY + Math.sin(rad) * (root.scopeRadius - 4)
            if (root.selected) {
                ctx.strokeStyle = Theme.scopeTickMajor
                ctx.lineWidth = 1.5
                ctx.beginPath()
                ctx.arc(rimX, rimY, 6, 0, Math.PI * 2)
                ctx.stroke()
            }

            ctx.fillStyle = root.lineColor
            ctx.globalAlpha = 1.0
            ctx.beginPath()
            ctx.arc(rimX, rimY, root.selected ? 3.5 : (root.hovered ? 3.0 : 2.5), 0, Math.PI * 2)
            ctx.fill()

            if (root.showLabel && root.labelText.length > 0) {
                var lblX = root.originX + Math.cos(rad) * (root.scopeRadius * 0.82)
                var lblY = root.originY + Math.sin(rad) * (root.scopeRadius * 0.82)
                ctx.font = "bold 10px monospace"
                ctx.textAlign = "center"
                ctx.textBaseline = "middle"
                if (root.selected) {
                    var tw = ctx.measureText(root.labelText).width + 10
                    ctx.fillStyle = Theme.scopeBackground
                    ctx.fillRect(lblX - tw * 0.5, lblY - 8, tw, 16)
                    ctx.strokeStyle = Theme.scopeTickMajor
                    ctx.lineWidth = 1
                    ctx.strokeRect(lblX - tw * 0.5, lblY - 8, tw, 16)
                }
                ctx.fillStyle = root.lineColor
                ctx.fillText(root.labelText, lblX, lblY)
            }
            ctx.restore()
            ctx.restore()
        }
    }
}
