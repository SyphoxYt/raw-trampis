import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import RawTrampis.Life

Window {
    id: root

    width: 1180
    height: 760
    minimumWidth: 860
    minimumHeight: 560
    visible: false
    color: "transparent"
    title: "RAWTRAMPIS LIFE"
    flags: Qt.Window | Qt.FramelessWindowHint

    property int currentSection: 0
    property bool isClosing: false
    property real panelProgress: 0.0
    readonly property int resizeMargin: 7
    readonly property var sectionTitles: [
        "Career Overview",
        "Levels Library",
        "Activity & Streaks",
        "Personal Records",
        "Badges Archive",
        "Session History",
        "Personal Insights",
        "Settings & Storage"
    ]

    function openDashboard() {
        closeFinishTimer.stop()
        isClosing = false
        if (root.visibility === Window.Minimized) {
            root.showNormal()
            root.raise()
            root.requestActivate()
            return
        }
        if (!visible) {
            if (x <= 0 && y <= 0 && Screen.width > width && Screen.height > height) {
                x = Math.round((Screen.width - width) / 2)
                y = Math.round((Screen.height - height) / 2)
            }
            visible = true
            panelProgress = Motion.reduced ? 1.0 : 0.0
        }
        if (!Motion.reduced) {
            panelAnim.stop()
            panelAnim.to = 1.0
            panelAnim.start()
        } else {
            panelProgress = 1.0
        }
        root.raise()
        root.requestActivate()
    }

    function closeDashboard() {
        if (!visible || isClosing) return
        if (badgeModal.isOpen) {
            badgeModal.close()
        }
        isClosing = true
        if (Motion.reduced) {
            panelProgress = 0.0
            root.visible = false
            root.isClosing = false
            LifeBackend.notifyWindowHidden()
        } else {
            panelAnim.stop()
            panelAnim.to = 0.0
            panelAnim.start()
            closeFinishTimer.restart()
        }
    }

    function toggleFromShortcut() {
        if (!visible || isClosing || root.visibility === Window.Minimized) {
            openDashboard()
        } else {
            closeDashboard()
        }
    }

    function toggleMaximize() {
        if (root.visibility === Window.Maximized) {
            root.showNormal()
        } else {
            root.showMaximized()
        }
    }

    NumberAnimation {
        id: panelAnim
        target: root
        property: "panelProgress"
        duration: Motion.standard
        easing.type: Motion.easeQuint
    }

    Timer {
        id: closeFinishTimer
        interval: Motion.standard
        onTriggered: {
            root.visible = false
            root.isClosing = false
            LifeBackend.notifyWindowHidden()
        }
    }

    Connections {
        target: LifeBackend
        function onToggleRequested() {
            root.toggleFromShortcut()
        }
        function onStatusToast(title, body) {
            toastBanner.show(title, body)
        }
    }

    Shortcut {
        sequences: ["Ctrl+N"]
        context: Qt.ApplicationShortcut
        enabled: root.visible
        onActivated: root.toggleFromShortcut()
    }

    Shortcut {
        sequence: "Escape"
        context: Qt.ApplicationShortcut
        enabled: root.visible
        onActivated: {
            if (badgeModal.isOpen) badgeModal.close()
            else root.closeDashboard()
        }
    }

    // Main Floating iOS 27 Liquid Glass Desktop Panel
    Item {
        id: panelFrame
        anchors.fill: parent
        opacity: root.panelProgress
        scale: Motion.reduced ? 1.0 : (0.94 + 0.06 * root.panelProgress)
        transform: Translate { y: Motion.reduced ? 0 : (1.0 - root.panelProgress) * 14 }

        // Outer translucent panel shell
        Rectangle {
            id: shellBg
            anchors.fill: parent
            radius: root.visibility === Window.Maximized ? 0 : LiquidTheme.radiusWindow
            clip: true
            color: LiquidTheme.windowBase
            border.width: root.visibility === Window.Maximized ? 0 : 1.2
            border.color: LiquidTheme.borderBright

            // Ambient iOS 27 Liquid Prism Mesh Orbs inside panel background
            Rectangle {
                width: 520
                height: 520
                radius: 260
                x: -140 + (root.currentSection * 28)
                y: -160
                opacity: 0.24
                gradient: Gradient {
                    GradientStop { position: 0.0; color: "#36D1DC" }
                    GradientStop { position: 0.6; color: Qt.rgba(0.21, 0.82, 0.86, 0.08) }
                    GradientStop { position: 1.0; color: "transparent" }
                }
                Behavior on x { NumberAnimation { duration: 700; easing.type: Easing.OutCubic } }
            }

            Rectangle {
                width: 560
                height: 560
                radius: 280
                x: parent.width - 340 - (root.currentSection * 22)
                y: parent.height - 340
                opacity: 0.22
                gradient: Gradient {
                    GradientStop { position: 0.0; color: "#7B61FF" }
                    GradientStop { position: 0.6; color: Qt.rgba(0.48, 0.38, 1.0, 0.08) }
                    GradientStop { position: 1.0; color: "transparent" }
                }
                Behavior on x { NumberAnimation { duration: 700; easing.type: Easing.OutCubic } }
            }

            // Inner specular top glaze across panel
            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 120
                radius: shellBg.radius
                gradient: Gradient {
                    GradientStop { position: 0.0; color: Qt.rgba(1, 1, 1, 0.11) }
                    GradientStop { position: 1.0; color: "transparent" }
                }
            }

            // Main Split Layout: Sidebar Rail + Right Workspace Panel
            RowLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 16

                LiquidSidebar {
                    Layout.fillHeight: true
                    currentIndex: root.currentSection
                    onSectionSelected: function(idx) {
                        if (root.currentSection !== idx) {
                            root.currentSection = idx
                            viewFade.restart()
                        }
                    }
                    onDragRequested: root.startSystemMove()
                }

                // Right Content Column
                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 14

                    // Draggable Panel Top Bar with Minimize, Maximize/Restore, and Close controls
                    GlassSurface {
                        id: titleBar
                        Layout.fillWidth: true
                        height: 52
                        radius: LiquidTheme.radiusHero
                        elevation: 1

                        // Full-width drag surface behind controls
                        MouseArea {
                            anchors.fill: parent
                            acceptedButtons: Qt.LeftButton
                            onPressed: root.startSystemMove()
                            onDoubleClicked: root.toggleMaximize()
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 18
                            anchors.rightMargin: 12
                            spacing: 12

                            ColumnLayout {
                                spacing: 0
                                Text {
                                    text: root.sectionTitles[root.currentSection] || "RAWTRAMPIS LIFE"
                                    color: LiquidTheme.textPrimary
                                    font.family: LiquidTheme.displayFont
                                    font.pixelSize: 16
                                    font.weight: Font.Bold
                                }
                                Text {
                                    text: "Ctrl+N to toggle  ·  Drag bar to move  ·  Edges to resize"
                                    color: LiquidTheme.textMuted
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 10
                                }
                            }

                            Item { Layout.fillWidth: true }

                            LiquidButton {
                                compact: true
                                iconName: "activity"
                                text: "Sync"
                                onClicked: {
                                    LifeBackend.reloadData()
                                    toastBanner.show("Synced", "Latest gameplay stats loaded")
                                }
                            }

                            // Window Chrome Controls: Minimize, Maximize/Restore, Close
                            GlassSurface {
                                radius: LiquidTheme.radiusPill
                                elevation: 0
                                implicitWidth: winBtns.implicitWidth + 10
                                implicitHeight: 34

                                Row {
                                    id: winBtns
                                    anchors.centerIn: parent
                                    spacing: 4

                                    LiquidButton {
                                        compact: true
                                        width: 30
                                        height: 26
                                        iconName: "minimize"
                                        onClicked: root.showMinimized()
                                    }

                                    LiquidButton {
                                        compact: true
                                        width: 30
                                        height: 26
                                        iconName: "maximize"
                                        onClicked: root.toggleMaximize()
                                    }

                                    LiquidButton {
                                        compact: true
                                        width: 30
                                        height: 26
                                        iconName: "close"
                                        accent: LiquidTheme.accentCoral
                                        onClicked: root.closeDashboard()
                                    }
                                }
                            }
                        }
                    }

                    // Active View Stage with smooth transition animation
                    Item {
                        id: viewStage
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        property real viewTransition: 1.0

                        NumberAnimation {
                            id: viewFade
                            target: viewStage
                            property: "viewTransition"
                            from: Motion.reduced ? 1.0 : 0.0
                            to: 1.0
                            duration: Motion.fast
                            easing.type: Motion.easeOut
                        }

                        opacity: viewTransition
                        transform: Translate { y: Motion.reduced ? 0 : (1.0 - viewStage.viewTransition) * 8 }

                        StackLayout {
                            anchors.fill: parent
                            currentIndex: root.currentSection

                            OverviewView {
                                onNavigateRequested: function(idx) {
                                    root.currentSection = idx
                                    viewFade.restart()
                                }
                            }
                            LevelsView {}
                            ActivityView {}
                            RecordsView {}
                            BadgesView {
                                onBadgeSelected: function(data) {
                                    badgeModal.openWith(data)
                                }
                            }
                            HistoryView {}
                            InsightsView {}
                            SettingsView {}
                        }
                    }
                }
            }

            // Subtle Resize Grip visual mark in bottom-right corner
            Canvas {
                visible: root.visibility !== Window.Maximized
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.rightMargin: 8
                anchors.bottomMargin: 8
                width: 14
                height: 14
                opacity: 0.45
                onPaint: {
                    var ctx = getContext("2d")
                    ctx.reset()
                    ctx.strokeStyle = "#DCE6F5"
                    ctx.lineWidth = 1.4
                    ctx.lineCap = "round"
                    ctx.beginPath()
                    ctx.moveTo(4, 12); ctx.lineTo(12, 4)
                    ctx.moveTo(8, 12); ctx.lineTo(12, 8)
                    ctx.stroke()
                }
            }

            // Toast Notification Overlay
            ToastBanner {
                id: toastBanner
                anchors.top: parent.top
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.topMargin: 18
                z: 40
            }

            // Full Badge Detail Modal
            BadgeDetailModal {
                id: badgeModal
                z: 50
            }
        }

        // 8-Way Frameless Panel Resize Edges & Corners (disabled when maximized)
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.topMargin: root.resizeMargin
            anchors.bottomMargin: root.resizeMargin
            width: root.resizeMargin
            cursorShape: Qt.SizeHorCursor
            onPressed: root.startSystemResize(Qt.LeftEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.topMargin: root.resizeMargin
            anchors.bottomMargin: root.resizeMargin
            width: root.resizeMargin
            cursorShape: Qt.SizeHorCursor
            onPressed: root.startSystemResize(Qt.RightEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: root.resizeMargin
            anchors.rightMargin: root.resizeMargin
            height: root.resizeMargin
            cursorShape: Qt.SizeVerCursor
            onPressed: root.startSystemResize(Qt.TopEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: root.resizeMargin
            anchors.rightMargin: root.resizeMargin
            height: root.resizeMargin
            cursorShape: Qt.SizeVerCursor
            onPressed: root.startSystemResize(Qt.BottomEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.left: parent.left
            anchors.top: parent.top
            width: root.resizeMargin * 2
            height: root.resizeMargin * 2
            cursorShape: Qt.SizeFDiagCursor
            onPressed: root.startSystemResize(Qt.TopEdge | Qt.LeftEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.right: parent.right
            anchors.top: parent.top
            width: root.resizeMargin * 2
            height: root.resizeMargin * 2
            cursorShape: Qt.SizeBDiagCursor
            onPressed: root.startSystemResize(Qt.TopEdge | Qt.RightEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            width: root.resizeMargin * 2
            height: root.resizeMargin * 2
            cursorShape: Qt.SizeBDiagCursor
            onPressed: root.startSystemResize(Qt.BottomEdge | Qt.LeftEdge)
        }
        MouseArea {
            visible: root.visibility !== Window.Maximized
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            width: root.resizeMargin * 2
            height: root.resizeMargin * 2
            cursorShape: Qt.SizeFDiagCursor
            onPressed: root.startSystemResize(Qt.BottomEdge | Qt.RightEdge)
        }
    }
}
