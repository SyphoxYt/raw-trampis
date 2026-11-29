pragma Singleton
import QtQuick

QtObject {
    id: motion

    readonly property bool reduced: typeof LifeBackend !== "undefined" ? LifeBackend.reducedMotion : false

    // Durations in ms (fast & crisp; near-zero under reduced motion)
    readonly property int micro: reduced ? 1 : 130
    readonly property int fast: reduced ? 1 : 200
    readonly property int standard: reduced ? 1 : 300
    readonly property int emphasis: reduced ? 1 : 440
    readonly property int chartGrow: reduced ? 1 : 520

    // Easing profiles
    readonly property int easeOut: Easing.OutCubic
    readonly property int easeQuint: Easing.OutQuint
    readonly property int easeInOut: Easing.InOutCubic
    readonly property int easeSpring: reduced ? Easing.OutCubic : Easing.OutBack

    function staggerDelay(index, stepMs) {
        if (reduced) return 0
        var s = stepMs !== undefined ? stepMs : 35
        return Math.min(280, Math.max(0, index) * s)
    }

    function scaleForPress(pressed, hovered) {
        if (reduced) return 1.0
        if (pressed) return 0.972
        if (hovered) return 1.012
        return 1.0
    }
}
