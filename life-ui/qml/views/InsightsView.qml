import QtQuick
import QtQuick.Layouts
import RawTrampis.Life

Flickable {
    id: insightsView
    contentWidth: width
    contentHeight: col.implicitHeight + 36
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    property var insights: []

    function refresh() {
        insights = LifeBackend.getInsightsList()
    }

    Component.onCompleted: refresh()
    Connections {
        target: LifeBackend
        function onDataUpdated() { insightsView.refresh() }
    }

    ColumnLayout {
        id: col
        width: insightsView.width - 8
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 16

        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: 92
            radius: LiquidTheme.radiusHero
            elevation: 2
            accentGlow: Qt.rgba(0.35, 0.89, 0.93, 0.14)

            RowLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16

                Rectangle {
                    width: 44
                    height: 44
                    radius: 13
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "#5AE4EC" }
                        GradientStop { position: 1.0; color: "#4E9EFF" }
                    }
                    LiquidIcon {
                        anchors.centerIn: parent
                        name: "insights"
                        size: 20
                        color: "#FFFFFF"
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    Text {
                        text: "Personal Trends & Milestones"
                        color: LiquidTheme.textPrimary
                        font.family: LiquidTheme.displayFont
                        font.pixelSize: 18
                        font.weight: Font.Bold
                    }
                    Text {
                        text: "Curated insights computed from your authentic Geometry Dash playtime, streaks, and level history."
                        color: LiquidTheme.textSecondary
                        font.family: LiquidTheme.bodyFont
                        font.pixelSize: 12
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                    }
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: insightsView.width >= 760 ? 2 : 1
            columnSpacing: LiquidTheme.gapGrid
            rowSpacing: LiquidTheme.gapGrid

            Repeater {
                model: insightsView.insights

                GlassSurface {
                    Layout.fillWidth: true
                    implicitHeight: 136
                    radius: LiquidTheme.radiusHero
                    elevation: 1
                    interactive: true
                    enterIndex: index
                    accentGlow: Qt.rgba(0.31, 0.62, 0.98, hovered ? 0.14 : 0.05)

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 6

                        Text {
                            text: modelData.title.toUpperCase()
                            color: LiquidTheme.accentCyan
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 10
                            font.weight: Font.Bold
                            font.letterSpacing: 1.0
                        }

                        Text {
                            Layout.fillWidth: true
                            text: modelData.headline
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.displayFont
                            font.pixelSize: 22
                            font.weight: Font.Bold
                            elide: Text.ElideRight
                        }

                        Text {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            text: modelData.detail
                            color: LiquidTheme.textSecondary
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 12
                            wrapMode: Text.WordWrap
                        }
                    }
                }
            }
        }
    }
}
