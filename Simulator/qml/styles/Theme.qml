pragma Singleton
import QtQuick 2.12

QtObject {
    property bool darkMode: true

    // Application surfaces & borders (from HTML design tokens)
    readonly property color background: darkMode ? "#031427" : "#F8F9FF"
    readonly property color surfaceLowest: darkMode ? "#000F21" : "#FFFFFF"
    readonly property color surfaceLow: darkMode ? "#0B1C30" : "#EFF4FF"
    readonly property color surface: darkMode ? "#102034" : "#E5EEFF"
    readonly property color surfaceHigh: darkMode ? "#1B2B3F" : "#DCE9FF"
    readonly property color surfaceHighest: darkMode ? "#26364A" : "#D3E4FE"

    readonly property color textPrimary: darkMode ? "#D3E4FE" : "#0B1C30"
    readonly property color textSecondary: darkMode ? "#BCC9C6" : "#3D4947"
    readonly property color border: darkMode ? "#3D4947" : "#BCC9C6"
    readonly property color outlineStrong: darkMode ? "#879391" : "#6D7A77"

    // Accent & tactical semantic colors
    readonly property color primary: darkMode ? "#6BD8CB" : "#00685F"
    readonly property color onPrimary: darkMode ? "#003732" : "#FFFFFF"
    readonly property color secondary: darkMode ? "#93CCFF" : "#006398"

    // Allegiance colors
    readonly property color hostile: darkMode ? "#FFB3AD" : "#B91A24"
    readonly property color hostileContainer: darkMode ? "#930013" : "#FFDAD7"
    readonly property color onHostileContainer: darkMode ? "#FFDAD7" : "#410004"

    readonly property color friendly: darkMode ? "#93CCFF" : "#006398"
    readonly property color friendlyContainer: darkMode ? "#004B73" : "#CCE5FF"

    readonly property color unknown: darkMode ? "#FFB95F" : "#855300"
    readonly property color unknownContainer: darkMode ? "#653E00" : "#FFDDB8"

    // Green is reserved exclusively for NEUTRAL contacts
    readonly property color neutral: darkMode ? "#4EDEA3" : "#006C49"
    readonly property color neutralContainer: darkMode ? "#005236" : "#6FFBBE"

    // Scope always stays dark navy in both Light and Dark modes; interior matches bay background
    readonly property color scopeBayBackground: darkMode ? "#000F21" : "#213145"
    readonly property color scopeBackground: scopeBayBackground
    readonly property color scopeCenterGlow: scopeBayBackground
    readonly property color scopeEdgeShade: scopeBayBackground
    readonly property color scopeBezelOuter: "#1A3550"
    readonly property color scopeDiscBorder: "#5CC6BA"
    readonly property color scopeRing: "#3B6C7E"
    readonly property color scopeTickMajor: "#D3E4FE"
    readonly property color scopeTickMinor: "#BCC9C6"
    readonly property color scopePrimary: "#6BD8CB"
    readonly property color scopeHostile: "#F87171"
    readonly property color scopeFriendly: "#60A5FA"
    readonly property color scopeUnknown: "#FBBF24"
    readonly property color scopeNeutral: "#34D399"

    function allegianceColor(allegiance) {
        if (allegiance === "HST") return hostile
        if (allegiance === "FRD") return friendly
        if (allegiance === "NEU") return neutral
        return unknown
    }

    function scopeAllegianceColor(allegiance) {
        if (allegiance === "HST") return scopeHostile
        if (allegiance === "FRD") return scopeFriendly
        if (allegiance === "NEU") return scopeNeutral
        return scopeUnknown
    }
}
