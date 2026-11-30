pragma Singleton
import QtQuick

QtObject {
    id: theme

    readonly property string displayFont: "Segoe UI"
    readonly property string bodyFont: "Segoe UI"
    readonly property string monoFont: "Consolas"

    readonly property string themeName: typeof LifeBackend !== "undefined" ? LifeBackend.themeName : "Liquid Glass"
    readonly property string customAccent: typeof LifeBackend !== "undefined" ? LifeBackend.customAccent : ""
    readonly property real bgIntensity: typeof LifeBackend !== "undefined" ? LifeBackend.bgIntensity : 0.85
    readonly property real baseOpacity: typeof LifeBackend !== "undefined" ? LifeBackend.glassOpacity : 0.78
    readonly property int baseCornerRadius: typeof LifeBackend !== "undefined" ? LifeBackend.cornerRadius : 18

    readonly property bool isArctic: themeName === "Arctic"
    readonly property bool isMinimal: themeName === "Minimal"

    // Surface fills tuned per theme
    readonly property color windowBase: {
        var a = Math.min(0.96, baseOpacity * (0.45 + 0.55 * bgIntensity) + 0.08)
        switch (themeName) {
            case "Arctic":   return Qt.rgba(0.92, 0.95, 0.99, Math.max(0.76, a))
            case "Midnight": return Qt.rgba(0.024, 0.036, 0.095, a)
            case "Obsidian": return Qt.rgba(0.032, 0.034, 0.042, Math.max(0.82, a))
            case "Aurora":   return Qt.rgba(0.025, 0.075, 0.095, a)
            case "Neon":     return Qt.rgba(0.055, 0.025, 0.110, a)
            case "Minimal":  return Qt.rgba(0.075, 0.082, 0.098, Math.max(0.84, a))
            default:         return Qt.rgba(0.038, 0.052, 0.092, a) // Liquid Glass
        }
    }

    readonly property color sidebarFill: {
        var a = Math.min(0.92, baseOpacity * (0.45 + 0.55 * bgIntensity))
        switch (themeName) {
            case "Arctic":   return Qt.rgba(0.96, 0.98, 1.00, Math.max(0.72, a))
            case "Midnight": return Qt.rgba(0.035, 0.052, 0.130, a)
            case "Obsidian": return Qt.rgba(0.048, 0.050, 0.060, Math.max(0.78, a))
            case "Aurora":   return Qt.rgba(0.038, 0.098, 0.118, a)
            case "Neon":     return Qt.rgba(0.078, 0.038, 0.145, a)
            case "Minimal":  return Qt.rgba(0.095, 0.104, 0.122, Math.max(0.80, a))
            default:         return Qt.rgba(0.050, 0.068, 0.115, a)
        }
    }

    readonly property color glassFill: {
        var a = Math.max(0.32, baseOpacity * 0.58)
        switch (themeName) {
            case "Arctic":   return Qt.rgba(1.00, 1.00, 1.00, Math.max(0.64, a))
            case "Midnight": return Qt.rgba(0.07, 0.10, 0.22, a)
            case "Obsidian": return Qt.rgba(0.09, 0.095, 0.11, Math.max(0.64, a))
            case "Aurora":   return Qt.rgba(0.07, 0.15, 0.19, a)
            case "Neon":     return Qt.rgba(0.12, 0.06, 0.21, a)
            case "Minimal":  return Qt.rgba(0.13, 0.14, 0.17, Math.max(0.68, a))
            default:         return Qt.rgba(0.09, 0.13, 0.21, a)
        }
    }

    readonly property color glassElevatedFill: {
        var a = Math.max(0.42, baseOpacity * 0.72)
        switch (themeName) {
            case "Arctic":   return Qt.rgba(1.00, 1.00, 1.00, Math.max(0.78, a))
            case "Midnight": return Qt.rgba(0.09, 0.13, 0.28, a)
            case "Obsidian": return Qt.rgba(0.12, 0.125, 0.145, Math.max(0.76, a))
            case "Aurora":   return Qt.rgba(0.09, 0.19, 0.24, a)
            case "Neon":     return Qt.rgba(0.16, 0.08, 0.27, a)
            case "Minimal":  return Qt.rgba(0.16, 0.175, 0.21, Math.max(0.78, a))
            default:         return Qt.rgba(0.12, 0.17, 0.27, a)
        }
    }

    readonly property color glassHoverFill: {
        var a = Math.max(0.50, baseOpacity * 0.80)
        switch (themeName) {
            case "Arctic":   return Qt.rgba(1.00, 1.00, 1.00, Math.max(0.88, a))
            case "Midnight": return Qt.rgba(0.13, 0.18, 0.36, a)
            case "Obsidian": return Qt.rgba(0.16, 0.17, 0.19, Math.max(0.84, a))
            case "Aurora":   return Qt.rgba(0.12, 0.24, 0.30, a)
            case "Neon":     return Qt.rgba(0.21, 0.11, 0.34, a)
            case "Minimal":  return Qt.rgba(0.19, 0.21, 0.25, Math.max(0.84, a))
            default:         return Qt.rgba(0.16, 0.22, 0.33, a)
        }
    }

    readonly property color modalOverlayTint: isArctic ? Qt.rgba(0.08, 0.14, 0.24, 0.44) : Qt.rgba(0.015, 0.025, 0.05, 0.72)

    // Borders & specular highlights
    readonly property color borderBright: isArctic
        ? Qt.rgba(0.08, 0.16, 0.28, 0.18)
        : (isMinimal ? Qt.rgba(1, 1, 1, 0.12) : Qt.rgba(1, 1, 1, 0.26))
    readonly property color borderSoft: isArctic ? Qt.rgba(0.08, 0.16, 0.28, 0.10) : Qt.rgba(1, 1, 1, 0.11)
    readonly property color borderSubtle: isArctic ? Qt.rgba(0.08, 0.16, 0.28, 0.07) : Qt.rgba(1, 1, 1, 0.06)
    readonly property color innerSheenTop: isMinimal ? Qt.rgba(1, 1, 1, 0.03) : (isArctic ? Qt.rgba(1, 1, 1, 0.55) : Qt.rgba(1, 1, 1, 0.14))
    readonly property color innerSheenMid: isMinimal ? "transparent" : (isArctic ? Qt.rgba(0.85, 0.94, 1.0, 0.12) : Qt.rgba(0.75, 0.88, 1.0, 0.03))
    readonly property color hoverCaustic: isMinimal ? Qt.rgba(1, 1, 1, 0.04) : Qt.rgba(accentCyan.r, accentCyan.g, accentCyan.b, 0.15)

    // Typography inks
    readonly property color textPrimary: isArctic ? "#0F172A" : "#F5F8FC"
    readonly property color textSecondary: isArctic ? "#3B4A62" : "#AEBACD"
    readonly property color textMuted: isArctic ? "#64748B" : "#74839B"

    // Theme default accents + optional user override
    readonly property color _themeDefaultAccent: {
        switch (themeName) {
            case "Arctic":   return "#007AFF"
            case "Midnight": return "#7C9EFF"
            case "Obsidian": return "#E2E8F0"
            case "Aurora":   return "#47DF8C"
            case "Neon":     return "#FF5EDB"
            case "Minimal":  return "#8FA3BF"
            default:         return "#5AE4EC"
        }
    }

    readonly property color accentCyan: customAccent.length > 0 ? customAccent : _themeDefaultAccent
    readonly property color accentBlue: {
        switch (themeName) {
            case "Aurora": return "#38BDF8"
            case "Neon":   return "#00F5D4"
            case "Arctic": return "#2DB5D8"
            case "Obsidian": return "#94A3B8"
            default:       return "#4E9EFF"
        }
    }
    readonly property color accentViolet: themeName === "Neon" ? "#A855F7" : "#A388FF"
    readonly property color accentEmerald: isArctic ? "#059669" : "#47DF8C"
    readonly property color accentAmber: isArctic ? "#D97706" : "#F7C348"
    readonly property color accentCoral: isArctic ? "#DC2626" : "#F87171"

    // Aurora background mesh orbs
    readonly property color orbColor1: {
        switch (themeName) {
            case "Midnight": return "#4F46E5"
            case "Arctic":   return "#93C5FD"
            case "Obsidian": return "#475569"
            case "Aurora":   return "#10B981"
            case "Neon":     return "#EC4899"
            case "Minimal":  return "transparent"
            default:         return "#36D1DC"
        }
    }
    readonly property color orbColor2: {
        switch (themeName) {
            case "Midnight": return "#7C3AED"
            case "Arctic":   return "#BAE6FD"
            case "Obsidian": return "#334155"
            case "Aurora":   return "#8B5CF6"
            case "Neon":     return "#06B6D4"
            case "Minimal":  return "transparent"
            default:         return "#7B61FF"
        }
    }

    // Dynamic radii scaled coherently from user cornerRadius setting (8..28)
    readonly property real radiusWindow: Math.round(baseCornerRadius * 1.44)
    readonly property real radiusHero: Math.round(baseCornerRadius * 1.22)
    readonly property real radiusCard: baseCornerRadius
    readonly property real radiusControl: Math.max(6, Math.round(baseCornerRadius * 0.67))
    readonly property real radiusPill: 999

    readonly property int padOuter: 20
    readonly property int padCard: 16
    readonly property int gapGrid: 12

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
            case "Uncommon":  return isArctic ? "#059669" : "#47DF8C"
            case "Rare":      return isArctic ? "#0284C7" : "#4E9EFF"
            case "Epic":      return isArctic ? "#7C3AED" : "#A388FF"
            case "Legendary": return isArctic ? "#D97706" : "#F7C348"
            case "Mythic":    return isArctic ? "#DB2777" : "#FF6AC2"
            case "Secret":    return isArctic ? "#9333EA" : "#C084FC"
            default:          return isArctic ? "#475569" : "#9CB0C9" // Common
        }
    }

    function raritySecondary(rarity) {
        switch (rarity) {
            case "Uncommon":  return "#28A78B"
            case "Rare":      return "#5AE4EC"
            case "Epic":      return "#667EEA"
            case "Legendary": return "#FF8E3C"
            case "Mythic":    return "#5AE4EC"
            case "Secret":    return "#38BDF8"
            default:          return "#6E7F97"
        }
    }
}
