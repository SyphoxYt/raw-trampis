import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import RawTrampis.Life

Flickable {
    id: settingsView
    contentWidth: width
    contentHeight: col.implicitHeight + 36
    clip: true
    boundsBehavior: Flickable.StopAtBounds

    FileDialog {
        id: exportDialog
        title: "Export RawTrampis Life Backup"
        fileMode: FileDialog.SaveFile
        nameFilters: ["JSON files (*.json)"]
        onAccepted: LifeBackend.exportData(selectedFile.toString())
    }

    FileDialog {
        id: importDialog
        title: "Import RawTrampis Life Backup"
        fileMode: FileDialog.OpenFile
        nameFilters: ["JSON files (*.json)"]
        onAccepted: LifeBackend.importData(selectedFile.toString())
    }

    ColumnLayout {
        id: col
        width: settingsView.width - 8
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 16

        // Appearance & Motion
        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: appearanceCol.implicitHeight + 36
            radius: LiquidTheme.radiusHero
            elevation: 1

            ColumnLayout {
                id: appearanceCol
                anchors.fill: parent
                anchors.margins: 18
                spacing: 16

                Text {
                    text: "Appearance & Motion"
                    color: LiquidTheme.textPrimary
                    font.family: LiquidTheme.displayFont
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                // Reduced Motion Row
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 14

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 2
                        Text {
                            text: "Reduced Motion"
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 14
                            font.weight: Font.Medium
                        }
                        Text {
                            text: "Minimizes spring bounces, chart grow sweeps, and ambient shimmer for instant static transitions."
                            color: LiquidTheme.textMuted
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 12
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }
                    }

                    LiquidToggle {
                        checked: LifeBackend.reducedMotion
                        onToggled: function(val) { LifeBackend.reducedMotion = val }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: LiquidTheme.borderSubtle
                }

                // Liquid Glass Opacity Slider
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 6

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            text: "Liquid Glass Surface Opacity"
                            color: LiquidTheme.textPrimary
                            font.family: LiquidTheme.bodyFont
                            font.pixelSize: 14
                            font.weight: Font.Medium
                        }
                        Item { Layout.fillWidth: true }
                        Text {
                            text: Math.round(LifeBackend.glassOpacity * 100) + "%"
                            color: LiquidTheme.accentCyan
                            font.family: LiquidTheme.displayFont
                            font.pixelSize: 13
                            font.weight: Font.Bold
                        }
                    }

                    Slider {
                        id: opacitySlider
                        Layout.fillWidth: true
                        from: 0.40
                        to: 0.95
                        value: LifeBackend.glassOpacity
                        onMoved: LifeBackend.glassOpacity = value

                        background: Rectangle {
                            x: opacitySlider.leftPadding
                            y: opacitySlider.topPadding + opacitySlider.availableHeight / 2 - height / 2
                            width: opacitySlider.availableWidth
                            height: 6
                            radius: 3
                            color: Qt.rgba(1, 1, 1, 0.10)

                            Rectangle {
                                width: opacitySlider.visualPosition * parent.width
                                height: parent.height
                                radius: 3
                                gradient: Gradient {
                                    orientation: Gradient.Horizontal
                                    GradientStop { position: 0.0; color: LiquidTheme.accentCyan }
                                    GradientStop { position: 1.0; color: LiquidTheme.accentBlue }
                                }
                            }
                        }

                        handle: Rectangle {
                            x: opacitySlider.leftPadding + opacitySlider.visualPosition * (opacitySlider.availableWidth - width)
                            y: opacitySlider.topPadding + opacitySlider.availableHeight / 2 - height / 2
                            width: 18
                            height: 18
                            radius: 9
                            color: "#FFFFFF"
                            border.width: 2
                            border.color: LiquidTheme.accentCyan
                        }
                    }
                }
            }
        }

        // Data Persistence & Backups
        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: dataCol.implicitHeight + 36
            radius: LiquidTheme.radiusHero
            elevation: 1

            ColumnLayout {
                id: dataCol
                anchors.fill: parent
                anchors.margins: 18
                spacing: 12

                Text {
                    text: "Storage, Backup & Recovery"
                    color: LiquidTheme.textPrimary
                    font.family: LiquidTheme.displayFont
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                Text {
                    text: "Active database path: " + LifeBackend.dataPath
                    color: LiquidTheme.textSecondary
                    font.family: LiquidTheme.monoFont
                    font.pixelSize: 11
                    wrapMode: Text.WrapAnywhere
                    Layout.fillWidth: true
                }

                Text {
                    text: "Every session is saved atomically with rolling backups and crash recovery directly inside your Geode mod directory."
                    color: LiquidTheme.textMuted
                    font.family: LiquidTheme.bodyFont
                    font.pixelSize: 12
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }

                RowLayout {
                    spacing: 10

                    LiquidButton {
                        primary: true
                        iconName: "export"
                        text: "Export Backup (.json)"
                        onClicked: exportDialog.open()
                    }

                    LiquidButton {
                        iconName: "import"
                        text: "Import History (.json)"
                        onClicked: importDialog.open()
                    }

                    LiquidButton {
                        iconName: "activity"
                        text: "Sync Now"
                        onClicked: LifeBackend.reloadData()
                    }
                }
            }
        }

        // Window Controls & Keyboard Shortcuts
        GlassSurface {
            Layout.fillWidth: true
            implicitHeight: keyCol.implicitHeight + 36
            radius: LiquidTheme.radiusHero
            elevation: 1

            ColumnLayout {
                id: keyCol
                anchors.fill: parent
                anchors.margins: 18
                spacing: 10

                Text {
                    text: "Panel Window & Shortcuts"
                    color: LiquidTheme.textPrimary
                    font.family: LiquidTheme.displayFont
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: 14
                    rowSpacing: 8

                    Repeater {
                        model: [
                            { k: "Ctrl + N", v: "Toggle RAWTRAMPIS LIFE panel open/closed from anywhere in GD" },
                            { k: "Esc", v: "Close detail modal or close panel back to Geometry Dash" },
                            { k: "Drag Header", v: "Move floating panel freely across your screen" },
                            { k: "Drag Edges / Corners", v: "Resize panel smoothly (or double-click titlebar to maximize)" }
                        ]

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 10
                            GlassSurface {
                                radius: 8
                                elevation: 0
                                implicitWidth: keyLbl.implicitWidth + 16
                                implicitHeight: 26
                                Text {
                                    id: keyLbl
                                    anchors.centerIn: parent
                                    text: modelData.k
                                    color: LiquidTheme.accentCyan
                                    font.family: LiquidTheme.monoFont
                                    font.pixelSize: 11
                                    font.weight: Font.Bold
                                }
                            }
                            Text {
                                Layout.fillWidth: true
                                text: modelData.v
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
}
