pragma Singleton
import QtQuick

QtObject {
    id: theme

    // Typography families (crisp cross-version Windows sans + mono)
    readonly property string displayFont: "Segoe UI"
    readonly property string bodyFont: "Segoe UI"
    readonly property string monoFont: "Consolas"

    // Surface opacities modulated by user glassOpacity setting
    readonly property real baseOpacity: typeof LifeBackend !== "undefined" ? LifeBackend.glassOpacity : 0.78

    // Primary color palette — iOS 27 Obsidian & Liquid Prism Glass
    readonly property color windowBase: Qt.rgba(0.035, 0.047, 0.082, Math.min(0.95, baseOpacity + 0.08))
    readonly property color sidebarFill: Qt.rgba(0.045, 0.060, 0.102, Math.min(0.92, baseOpacity))
    readonly property color glassFill: Qt.rgba(0.09, 0.12, 0.19, Math.max(0.32, baseOpacity * 0.56))
    readonly property color glassElevatedFill: Qt.rgba(0.12, 0.16, 0.25, Math.max(0.40, baseOpacity * 0.68))
    readonly property color glassHoverFill: Qt.rgba(0.16, 0.21, 0.31, Math.max(0.48, baseOpacity * 0.76))
    readonly property color modalOverlayTint: Qt.rgba(0.02, 0.03, 0.06, 0.68)

    // Specular glass borders and highlights
    readonly property color borderBright: Qt.rgba(1.0, 1.0, 1.0, 0.26)
    readonly property color borderSoft: Qt.rgba(1.0, 1.0, 1.0, 0.11)
    readonly property color borderSubtle: Qt.rgba(1.0, 1.0, 1.0, 0.06)
    readonly property color innerSheenTop: Qt.rgba(1.0, 1.0, 1.0, 0.14)
    readonly property color innerSheenMid: Qt.rgba(0.75, 0.88, 1.0, 0.03)
    readonly property color hoverCaustic: Qt.rgba(0.65, 0.90, 1.0, 0.12)

    // Inks
    readonly property color textPrimary: "#F5F8FC"
    readonly property color textSecondary: "#AEBACD"
    readonly property color textMuted: "#74839B"

    // Accents
    readonly property color accentCyan: "#5AE4EC"
    readonly property color accentBlue: "#4E9EFF"
    readonly property color accentViolet: "#A388FF"
    readonly property color accentEmerald: "#47DF8C"
    readonly property color accentAmber: "#F7C348"
    readonly property color accentCoral: "#F87171"

    // Geometry radii
    readonly property real radiusWindow: 26
    readonly property real radiusHero: 22
    readonly property real radiusCard: 18
    readonly property real radiusControl: 12
    readonly property real radiusPill: 999

    // Layout spacing
    readonly property int padOuter: 22
    readonly property int padCard: 18
    readonly property int gapGrid: 14

    function difficultyColor(diff, isDemon) {
        var d = (diff || "").toLowerCase()
        if (isDemon || d.indexOf("demon") !== -1) {
            if (d.indexOf("extreme") !== -1) return "#FF5370"
            if (d.indexOf("insane") !== -1) return "#D458FF"
            if (d.indexOf("hard") !== -1) return "#FF7A59"
            if (d.indexOf("medium") !== -1) return "#FFA64D"
            return "#7C9EFF"
        }
        if (d.indexOf("insane") !== -1) return "#F468D7"
        if (d.indexOf("harder") !== -1) return "#FF8A65"
        if (d.indexOf("hard") !== -1) return "#F7C348"
        if (d.indexOf("normal") !== -1) return "#47DF8C"
        if (d.indexOf("easy") !== -1) return "#4E9EFF"
        if (d.indexOf("auto") !== -1) return "#5AE4EC"
        return textSecondary
    }

    function rarityPrimary(rarity) {
        switch (rarity) {
            case "Uncommon": return "#47DF8C"
            case "Rare": return "#4E9EFF"
            case "Epic": return "#A388FF"
            case "Legendary": return "#F7C348"
            case "Mythic": return "#FF6AC2"
            default: return "#9CB0C9" // Common
        }
    }

    function raritySecondary(rarity) {
        switch (rarity) {
            case "Uncommon": return "#28A78B"
            case "Rare": return "#5AE4EC"
            case "Epic": return "#667EEA"
            case "Legendary": return "#FF8E3C"
            case "Mythic": return "#5AE4EC"
            default: return "#6E7F97"
        }
    }
}
