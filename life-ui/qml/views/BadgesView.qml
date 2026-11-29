import QtQuick
import QtQuick.Layouts
import RawTrampis.Life

Item {
    id: badgesView

    property string categoryFilter: "All"
    property int statusFilter: 0 // 0=All, 1=Unlocked, 2=Locked

    signal badgeSelected(var badgeData)

    ColumnLayout {
        anchors.fill: parent
        spacing: 14

        // Collection Header & Progress Bar
        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: 92
            radius: LiquidTheme.radiusHero
            elevation: 2
            accentGlow: Qt.rgba(0.64, 0.53, 1.0, 0.14)

            RowLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 18

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 6

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            text: "Achievement & Badge Archive"
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.displayFont
                            font.pixelSize: 17
                            font.weight: Font.Bold
                        }
                        Item { Layout.fillWidth: true }
                        Text {
                            text: LifeBackend.unlockedBadgesCount + " of " + LifeBackend.totalBadgesCount + " Unlocked (" + Math.round(LifeBackend.badgeCompletionPct) + "%)"
                            color: LiquidTheme.accentCyan
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 12
                            font.weight: Font.DemiBold
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 7
                        radius: 3.5
                        color: Qt.rgba(1, 1, 1, 0.08)

                        Rectangle {
                            height: parent.height
                            width: parent.width * Math.max(0.0, Math.min(1.0, LifeBackend.badgeCompletionPct / 100.0))
                            radius: 3.5
                            gradient: Gradient {
                                orientation: Gradient.Horizontal
                                GradientStop { position: 0.0; color: LiquidTheme.accentCyan }
                                GradientStop { position: 1.0; color: LiquidTheme.accentViolet }
                            }
                            Behavior on width { NumberAnimation { duration: Motion.standard; easing.type: Motion.easeOut } }
                        }
                    }

                    Text {
                        text: "Click any badge to inspect its custom emblem artwork, unlock criteria, or pin it to your Overview showcase."
                        color: LiquidTheme.textMuted
                        font.family: LiquidTheme.bodyFont
                        font.pixelSize: 11
                    }
                }
            }
        }

        // Category & Status Filter Pills
        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: filterFlow.implicitHeight + 16
            radius: LiquidTheme.radiusCard
            elevation: 1

            Flow {
                id: filterFlow
                anchors.fill: parent
                anchors.margins: 8
                spacing: 6

                Repeater {
                    model: ["All", "Time", "Deaths", "Progression", "Dedication", "Levels"]
                    LiquidButton {
                        compact: true
                        text: modelData
                        active: badgesView.categoryFilter === modelData
                        onClicked: badgesView.categoryFilter = modelData
                    }
                }

                Item { width: 14; height: 1 }

                Repeater {
                    model: [
                        { label: "All States", val: 0 },
                        { label: "Unlocked", val: 1 },
                        { label: "Locked", val: 2 }
                    ]
                    LiquidButton {
                        compact: true
                        text: modelData.label
                        active: badgesView.statusFilter === modelData.val
                        onClicked: badgesView.statusFilter = modelData.val
                    }
                }
            }
        }

        // Responsive Badge Grid (Flow auto-collapses filtered items with zero gaps)
        Flickable {
            id: gridFlick
            Layout.fillWidth: true
            Layout.fillHeight: true
            contentWidth: width
            contentHeight: badgeFlow.implicitHeight + 24
            clip: true
            boundsBehavior: Flickable.StopAtBounds

            readonly property int cols: Math.max(2, Math.floor((width + 12) / 210))
            readonly property real cardW: Math.floor((width - (cols - 1) * 12) / cols)

            Flow {
                id: badgeFlow
                width: gridFlick.width
                spacing: 12

                Repeater {
                    model: LifeBackend.badgesModel

                    BadgeCard {
                        readonly property bool matchesCat: badgesView.categoryFilter === "All" || model.category === badgesView.categoryFilter
                        readonly property bool matchesStatus: badgesView.statusFilter === 0
                            || (badgesView.statusFilter === 1 && model.unlocked)
                            || (badgesView.statusFilter === 2 && !model.unlocked)

                        visible: matchesCat && matchesStatus
                        width: gridFlick.cardW
                        height: 198
                        badgeId: model.badgeId
                        name: model.name
                        category: model.category
                        rarity: model.rarity
                        artType: model.artType
                        unlocked: model.unlocked
                        progress: model.progress
                        progressText: model.progressText
                        showcased: model.showcased
                        enterIndex: Math.min(index, 12)

                        onClicked: badgesView.badgeSelected({
                            badgeId: model.badgeId,
                            name: model.name,
                            category: model.category,
                            rarity: model.rarity,
                            description: model.description,
                            conditionText: model.conditionText,
                            artType: model.artType,
                            unlocked: model.unlocked,
                            unlockedAt: model.unlockedAt,
                            progress: model.progress,
                            progressText: model.progressText,
                            showcased: model.showcased
                        })
                    }
                }
            }
        }
    }
}
