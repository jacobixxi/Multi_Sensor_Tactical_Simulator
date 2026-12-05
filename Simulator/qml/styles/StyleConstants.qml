pragma Singleton
import QtQuick 2.12

QtObject {
    readonly property string fontSans: "sans-serif"
    readonly property string fontMono: "monospace"

    readonly property int fontSizeTitleLg: 16
    readonly property int fontSizeTitleSm: 13
    readonly property int fontSizeBody: 12
    readonly property int fontSizeLabel: 11
    readonly property int fontSizeMicro: 10

    readonly property int spacingXs: 4
    readonly property int spacingSm: 8
    readonly property int spacingMd: 12
    readonly property int spacingLg: 16

    readonly property int radiusSm: 2
    readonly property int radiusMd: 4

    readonly property int rowHeightCompact: 28
    readonly property int inputHeight: 30
    readonly property int buttonHeight: 30
}
