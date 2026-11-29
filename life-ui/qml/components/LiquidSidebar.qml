import QtQuick
import QtQuick.Layouts
import RawTrampis.Life

Item {
    id: sidebar
    property int currentIndex: 0
    property var items: [
        { title: "Overview", icon: "overview" },
        { title: "Levels", icon: "levels" },
        { title: "Activity", icon: "activity" },
        { title: "Records", icon: "records" },
        { title: "Badges", icon: "badges" },
        { title: "History", icon: "history" },
        { title: "Insights", icon: "insights" },
        { title: "Settings", icon: "settings" }
    ]

    signal sectionSelected(int index)
    signal dragRequested()

    implicitWidth: 218

    GlassSurface {
        anchors.fill: parent
        radius: LiquidTheme.radiusHero
        elevation: 1
        tintColor: LiquidTheme.sidebarFill

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 14
            spacing: 12

            // Brand / Draggable Header inside sidebar
            Item {
                Layout.fillWidth: true
                height: 54

                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton
                    onPressed: sidebar.dragRequested()
                }

                RowLayout {
                    anchors.fill: parent
                    spacing: 10

                    Rectangle {
                        width: 36
                        height: 36
                        radius: 11
                        gradient: Gradient {
                            GradientStop { position: 0.0; color: "#7B61FF" }
                            GradientStop { position: 1.0; color: "#36D1DC" }
                        }
                        border.width: 1
                        border.color: Qt.rgba(1, 1, 1, 0.35)

                        LiquidIcon {
                            anchors.centerIn: parent
                            name: "insights"
                            size: 18
                            color: "#FFFFFF"
                        }
                    }

                    ColumnLayout {
                        spacing: 1
                        Text {
                            text: "RAWTRAMPIS"
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.displayFont
                            font.pixelSize: 13
                            font.weight: Font.Bold
                            font.letterSpacing: 1.1
                        }
                        Text {
                            text: "LIFE  v6.0"
                            color: LiquidTheme.accentCyan
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 11
                            font.weight: Font.DemiBold
                            font.letterSpacing: 0.6
                        }
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: LiquidTheme.borderSubtle
            }

            // Navigation stack with smooth sliding liquid indicator pill
            Item {
                id: navListContainer
                Layout.fillWidth: true
                Layout.fillHeight: true

                readonly property real rowHeight: 40
                readonly property real rowGap: 4

                // Sliding active glass pill behind selected item
                Rectangle {
                    id: activePill
                    width: parent.width
                    height: navListContainer.rowHeight
                    y: sidebar.currentIndex * (navListContainer.rowHeight + navListContainer.rowGap)
                    radius: LiquidTheme.radiusControl + 2
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0.0; color: Qt.rgba(0.35, 0.89, 0.93, 0.24) }
                        GradientStop { position: 1.0; color: Qt.rgba(0.31, 0.62, 0.98, 0.14) }
                    }
                    border.width: 1
                    border.color: Qt.rgba(0.55, 0.92, 0.98, 0.40)

                    Behavior on y {
                        NumberAnimation {
                            duration: Motion.standard
                            easing.type: Motion.easeSpring
                        }
                    }

                    // Active left specular accent bar
                    Rectangle {
                        width: 3
                        height: 18
                        radius: 2
                        x: 6
                        anchors.verticalCenter: parent.verticalCenter
                        color: LiquidTheme.accentCyan
                    }
                }

                Column {
                    anchors.fill: parent
                    spacing: navListContainer.rowGap

                    Repeater {
                        model: sidebar.items

                        Item {
                            id: navItem
                            width: navListContainer.width
                            height: navListContainer.rowHeight

                            readonly property bool isCurrent: index === sidebar.currentIndex

                            Rectangle {
                                anchors.fill: parent
                                radius: LiquidTheme.radiusControl + 2
                                color: navMouse.containsMouse && !navItem.isCurrent
                                    ? Qt.rgba(1, 1, 1, 0.07)
                                    : "transparent"
                                Behavior on color { ColorAnimation { duration: Motion.micro } }
                            }

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 16
                                anchors.rightMargin: 12
                                spacing: 11

                                LiquidIcon {
                                    name: modelData.icon
                                    size: 16
                                    color: navItem.isCurrent ? LiquidTheme.accentCyan : (navMouse.containsMouse ? LiquidTheme.textPrimary : LiquidTheme.textSecondary)
                                }

                                Text {
                                    Layout.fillWidth: true
                                    text: modelData.title
                                    color: navItem.isCurrent ? LiquidTheme.textPrimary : (navMouse.containsMouse ? LiquidTheme.textPrimary : LiquidTheme.textSecondary)
                                    font.family: LiquidTheme.bodyFont
                                    font.pixelSize: 13
                                    font.weight: navItem.isCurrent ? Font.DemiBold : Font.Medium
                                    Behavior on color { ColorAnimation { duration: Motion.micro } }
                                }

                                // Live count badge for Badges
                                Rectangle {
                                    visible: modelData.icon === "badges"
                                    radius: 9
                                    color: Qt.rgba(1, 1, 1, 0.10)
                                    border.width: 1
                                    border.color: Qt.rgba(1, 1, 1, 0.14)
                                    implicitWidth: badgeCountLbl.implicitWidth + 12
                                    implicitHeight: 18

                                    Text {
                                        id: badgeCountLbl
                                        anchors.centerIn: parent
                                        text: LifeBackend.unlockedBadgesCount + "/" + LifeBackend.totalBadgesCount
                                        color: LiquidTheme.textSecondary
                                        font.family: LiquidTheme.bodyFont
                                        font.pixelSize: 10
                                        font.weight: Font.DemiBold
                                    }
                                }
                            }

                            MouseArea {
                                id: navMouse
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: sidebar.sectionSelected(index)
                            }
                        }
                    }
                }
            }

            // Live status pill at bottom of sidebar
            GlassSurface {
                Layout.fillWidth: true
                height: 52
                radius: LiquidTheme.radiusControl + 2
                elevation: 0

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    spacing: 9

                    Rectangle {
                        width: 8
                        height: 8
                        radius: 4
                        color: LiquidTheme.accentEmerald

                        SequentialAnimation on opacity {
                            running: !Motion.reduced
                            loops: Animation.Infinite
                            NumberAnimation { from: 1.0; to: 0.35; duration: 1400; easing.type: Easing.InOutSine }
                            NumberAnimation { from: 0.35; to: 1.0; duration: 1400; easing.type: Easing.InOutSine }
                        }
                    }

                    ColumnLayout {
                        spacing: 1
                        Text {
                            text: "Synced"
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 11
                            font.weight: Font.DemiBold
                        }
                        Text {
                            text: LifeBackend.lastSyncText
                            color: LiquidTheme.textMuted
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 10
                        }
                    }
                }
            }
        }
    }
}
