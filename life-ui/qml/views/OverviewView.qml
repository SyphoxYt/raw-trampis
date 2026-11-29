import QtQuick
import QtQuick.Layouts
import RawTrampis.Life

Flickable {
    id: view
    contentWidth: width
    contentHeight: col.implicitHeight + 36
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    signal navigateRequested(int sectionIndex)
    signal badgeSelected(var badgeObj)

    ColumnLayout {
        id: col
        width: view.width - 8
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 16

        // Hero Banner — Total Time Played
        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: Math.max(168, heroContent.implicitHeight + 44)
            radius: LiquidTheme.radiusHero
            elevation: 2
            enterIndex: 0
            accentGlow: Qt.rgba(0.35, 0.89, 0.93, 0.14)

            RowLayout {
                id: heroContent
                anchors.fill: parent
                anchors.margins: 24
                spacing: 24

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    RowLayout {
                        spacing: 8
                        Rectangle {
                            width: 8
                            height: 8
                            radius: 4
                            color: LiquidTheme.accentCyan
                        }
                        Text {
                            text: "TOTAL TIME PLAYED"
                            color: LiquidTheme.accentCyan
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 11
                            font.weight: Font.Bold
                            font.letterSpacing: 1.5
                        }
                    }

                    RowLayout {
                        spacing: 10
                        AnimatedCounter {
                            targetValue: LifeBackend.totalHours
                            decimals: LifeBackend.totalHours < 10 ? 1 : 0
                            font.pixelSize: 48
                            font.weight: Font.Bold
                        }
                        Text {
                            text: "HOURS"
                            color: LiquidTheme.textSecondary
                            font.family: LiquidTheme.displayFont
                            font.pixelSize: 18
                            font.weight: Font.DemiBold
                            font.letterSpacing: 1.2
                            Layout.alignment: Qt.AlignBottom
                            Layout.bottomMargin: 8
                        }
                    }

                    // Equivalent Days & Years pills
                    Flow {
                        Layout.fillWidth: true
                        spacing: 10

                        GlassSurface {
                            radius: LiquidTheme.radiusPill
                            elevation: 0
                            implicitWidth: eqDays.implicitWidth + 24
                            implicitHeight: 30
                            Row {
                                id: eqDays
                                anchors.centerIn: parent
                                spacing: 6
                                Text {
                                    text: LifeBackend.totalDays.toFixed(1) + " days"
                                    color: LiquidTheme.textPrimary
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 12
                                    font.weight: Font.DemiBold
                                }
                                Text {
                                    text: "equivalent"
                                    color: LiquidTheme.textMuted
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 12
                                }
                            }
                        }

                        GlassSurface {
                            radius: LiquidTheme.radiusPill
                            elevation: 0
                            implicitWidth: eqYears.implicitWidth + 24
                            implicitHeight: 30
                            Row {
                                id: eqYears
                                anchors.centerIn: parent
                                spacing: 6
                                Text {
                                    text: LifeBackend.totalYears.toFixed(2) + " years"
                                    color: LiquidTheme.textPrimary
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 12
                                    font.weight: Font.DemiBold
                                }
                                Text {
                                    text: "in Geometry Dash"
                                    color: LiquidTheme.textMuted
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 12
                                }
                            }
                        }

                        GlassSurface {
                            radius: LiquidTheme.radiusPill
                            elevation: 0
                            implicitWidth: eqStreak.implicitWidth + 24
                            implicitHeight: 30
                            Row {
                                id: eqStreak
                                anchors.centerIn: parent
                                spacing: 6
                                LiquidIcon {
                                    name: "flame"
                                    size: 13
                                    color: LiquidTheme.accentAmber
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                Text {
                                    text: LifeBackend.currentStreak + "d streak"
                                    color: LiquidTheme.textPrimary
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 12
                                    font.weight: Font.DemiBold
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                        }
                    }
                }

                // Showcase Badges Shelf inside Hero
                ColumnLayout {
                    visible: view.width > 720
                    spacing: 8
                    Layout.alignment: Qt.AlignVCenter

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            text: "SHOWCASE"
                            color: LiquidTheme.textMuted
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 10
                            font.weight: Font.Bold
                            font.letterSpacing: 1.0
                        }
                        Item { Layout.fillWidth: true }
                        LiquidButton {
                            compact: true
                            text: "View Badges"
                            onClicked: view.navigateRequested(4)
                        }
                    }

                    Row {
                        spacing: 8
                        Repeater {
                            model: LifeBackend.showcaseBadges.length > 0 ? Math.min(4, LifeBackend.showcaseBadges.length) : 0
                            GlassSurface {
                                readonly property var sb: LifeBackend.showcaseBadges[index]
                                width: 62
                                height: 76
                                radius: 14
                                elevation: 0
                                interactive: true
                                onClicked: view.navigateRequested(4)

                                ColumnLayout {
                                    anchors.fill: parent
                                    anchors.margins: 6
                                    spacing: 3
                                    BadgeArtwork {
                                        Layout.alignment: Qt.AlignHCenter
                                        size: 42
                                        artType: sb.artType || "prism_focus"
                                        rarity: sb.rarity || "Common"
                                        unlocked: sb.unlocked !== false
                                    }
                                    Text {
                                        Layout.fillWidth: true
                                        horizontalAlignment: Text.AlignHCenter
                                        text: sb.name || ""
                                        color: LiquidTheme.textSecondary
                                        font.family: LiquidTheme.bodyFont
                                        font.pixelSize: 9
                                        elide: Text.ElideRight
                                    }
                                }
                            }
                        }

                        GlassSurface {
                            visible: LifeBackend.showcaseBadges.length === 0
                            width: 210
                            height: 76
                            radius: 14
                            elevation: 0
                            interactive: true
                            onClicked: view.navigateRequested(4)
                            Column {
                                anchors.centerIn: parent
                                spacing: 3
                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Showcase Ready"
                                    color: LiquidTheme.textPrimary
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 12
                                    font.weight: Font.DemiBold
                                }
                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "Unlock badges to pin here"
                                    color: LiquidTheme.textMuted
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 11
                                }
                            }
                        }
                    }
                }
            }
        }

        // Primary 6 Stat Cards
        GridLayout {
            Layout.fillWidth: true
            columns: view.width >= 820 ? 3 : 2
            columnSpacing: LiquidTheme.gapGrid
            rowSpacing: LiquidTheme.gapGrid

            StatCard {
                Layout.fillWidth: true
                label: "Total Hours Played"
                value: LifeBackend.totalHours
                decimals: 1
                suffix: "h"
                subtitle: LifeBackend.formatDuration(LifeBackend.totalPlaytimeSec) + " active"
                iconName: "history"
                accent: LiquidTheme.accentCyan
                enterIndex: 1
                onClicked: view.navigateRequested(2)
            }

            StatCard {
                Layout.fillWidth: true
                label: "Total Deaths"
                value: LifeBackend.totalDeaths
                subtitle: LifeBackend.mostDeathsCount > 0 ? ("Peak: " + LifeBackend.mostDeathsCount + " on one level") : "Across all runs"
                iconName: "skull"
                accent: LiquidTheme.accentCoral
                enterIndex: 2
                onClicked: view.navigateRequested(1)
            }

            StatCard {
                Layout.fillWidth: true
                label: "Total Attempts"
                value: LifeBackend.totalAttempts
                subtitle: "Normal & Practice combined"
                iconName: "activity"
                accent: LiquidTheme.accentViolet
                enterIndex: 3
                onClicked: view.navigateRequested(1)
            }

            StatCard {
                Layout.fillWidth: true
                label: "Unique Levels Played"
                value: LifeBackend.uniqueLevels
                subtitle: "Tracked individual levels"
                iconName: "levels"
                accent: LiquidTheme.accentBlue
                enterIndex: 4
                onClicked: view.navigateRequested(1)
            }

            StatCard {
                Layout.fillWidth: true
                label: "Completed Levels"
                value: LifeBackend.completedLevels
                subtitle: LifeBackend.uniqueLevels > 0
                    ? (Math.round(100 * LifeBackend.completedLevels / LifeBackend.uniqueLevels) + "% clear rate")
                    : "Normal mode clears"
                iconName: "check"
                accent: LiquidTheme.accentEmerald
                enterIndex: 5
                onClicked: view.navigateRequested(1)
            }

            StatCard {
                Layout.fillWidth: true
                label: "Longest Session"
                valueText: LifeBackend.formatDuration(LifeBackend.longestSessionMinutes * 60)
                subtitle: "Avg session: " + LifeBackend.formatDuration(LifeBackend.avgSessionMinutes * 60)
                iconName: "flame"
                accent: LiquidTheme.accentAmber
                enterIndex: 6
                onClicked: view.navigateRequested(5)
            }
        }

        // Personal Highlights Header
        RowLayout {
            Layout.fillWidth: true
            Layout.topMargin: 4
            Text {
                text: "Personal Highlights"
                color: LiquidTheme.textPrimary
                font.family: LiquidTheme.displayFont
                font.pixelSize: 16
                font.weight: Font.DemiBold
            }
            Item { Layout.fillWidth: true }
            LiquidButton {
                compact: true
                text: "All Records"
                onClicked: view.navigateRequested(3)
            }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: view.width >= 820 ? 3 : 2
            columnSpacing: LiquidTheme.gapGrid
            rowSpacing: LiquidTheme.gapGrid

            Repeater {
                model: [
                    { title: "Most Played Level", val: LifeBackend.mostPlayedLevel, sub: LifeBackend.mostPlayedHoursText + " logged", icon: "levels", accent: LiquidTheme.accentCyan },
                    { title: "Hardest Attempted", val: LifeBackend.hardestLevelAttempted, sub: "Highest difficulty tier entered", icon: "flame", accent: LiquidTheme.accentAmber },
                    { title: "Hardest Completed", val: LifeBackend.hardestLevelCompleted, sub: "Hardest beaten level", icon: "records", accent: LiquidTheme.accentEmerald },
                    { title: "Most Deaths (Level)", val: LifeBackend.mostDeathsLevel, sub: LifeBackend.mostDeathsCount.toLocaleString() + " deaths recorded", icon: "skull", accent: LiquidTheme.accentCoral },
                    { title: "Most Time Spent", val: LifeBackend.mostTimeLevel, sub: LifeBackend.mostTimeText + " invested", icon: "history", accent: LiquidTheme.accentBlue },
                    { title: "Total Completed", val: LifeBackend.completedLevels + " Levels", sub: "Hardest Demon: " + LifeBackend.hardestDemonCompleted, icon: "badges", accent: LiquidTheme.accentViolet }
                ]

                GlassSurface {
                    Layout.fillWidth: true
                    implicitHeight: 92
                    radius: LiquidTheme.radiusCard
                    elevation: 1
                    interactive: true
                    accentGlow: Qt.rgba(modelData.accent.r, modelData.accent.g, modelData.accent.b, 0.06)
                    onClicked: view.navigateRequested(1)

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 14
                        spacing: 4

                        RowLayout {
                            Layout.fillWidth: true
                            Text {
                                Layout.fillWidth: true
                                text: modelData.title.toUpperCase()
                                color: LiquidTheme.textMuted
                                font.family: LiquidTheme.bodyFont
                                font.pixelSize: 10
                                font.weight: Font.Bold
                                font.letterSpacing: 0.7
                                elide: Text.ElideRight
                            }
                            LiquidIcon {
                                name: modelData.icon
                                size: 13
                                color: modelData.accent
                            }
                        }

                        Text {
                            Layout.fillWidth: true
                            text: modelData.val
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.displayFont
                            font.pixelSize: 15
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }

                        Text {
                            Layout.fillWidth: true
                            text: modelData.sub
                            color: LiquidTheme.textSecondary
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 11
                            elide: Text.ElideRight
                        }
                    }
                }
            }
        }

        // Interactive Activity Chart
        ActivityChart {
            Layout.fillWidth: true
            implicitHeight: 288
        }

        // 26-Week Contribution Heatmap
        ContributionHeatmap {
            Layout.fillWidth: true
            implicitHeight: 196
        }
    }
}
