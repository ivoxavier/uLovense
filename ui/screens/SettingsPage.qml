/*
 * 2022-2026  Ivo Xavier
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; version 3.
 *
 * uLovense is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */



import QtQuick 2.7
import Lomiri.Components 1.3

Page {
    id: settingsPage

    header: PageHeader {
        id: settingsHeader
        title: i18n.tr("Settings")
    }

    Rectangle {
        anchors.fill: parent
        color: appTheme.backgroundColor
    }

    Flickable {
        anchors {
            top: settingsHeader.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        contentHeight: settingsColumn.height + units.gu(6)
        clip: true

        Column {
            id: settingsColumn

            anchors {
                left: parent.left
                right: parent.right
                top: parent.top
                margins: units.gu(3)
            }

            spacing: units.gu(3)

            Label {
                text: i18n.tr("Appearance")
                color: appTheme.textPrimaryColor
                font.pixelSize: units.gu(2.5)
                font.bold: true
            }

            Rectangle {
                width: parent.width
                height: themeCardColumn.height + units.gu(4)
                radius: units.gu(2)
                color: appTheme.surfaceColor
                border.color: appTheme.surfaceBorderColor

                Column {
                    id: themeCardColumn

                    anchors {
                        left: parent.left
                        right: parent.right
                        top: parent.top
                        margins: units.gu(2)
                    }

                    spacing: units.gu(1.5)

                    Label {
                        text: i18n.tr("App theme")
                        color: appTheme.textPrimaryColor
                        font.pixelSize: units.gu(2)
                        font.bold: true
                    }

                    Label {
                        width: parent.width
                        wrapMode: Text.WordWrap
                        text: i18n.tr("Choose between the original uLovense theme, Dark, or Light.")
                        color: appTheme.textSecondaryColor
                        font.pixelSize: units.gu(1.5)
                    }

                    Repeater {
                        model: [
                            {
                                "mode": "default",
                                "label": i18n.tr("Current (uLovense)"),
                                "description": i18n.tr("Signature deep violet look"),
                                "bgSwatch": "#101018",
                                "accentSwatch": "#C879FF"
                            },
                            {
                                "mode": "dark",
                                "label": i18n.tr("Dark"),
                                "description": i18n.tr("Neutral dark interface"),
                                "bgSwatch": "#111111",
                                "accentSwatch": "#BB86FC"
                            },
                            {
                                "mode": "light",
                                "label": i18n.tr("Light"),
                                "description": i18n.tr("Bright light interface"),
                                "bgSwatch": "#F5F5F7",
                                "accentSwatch": "#7E22CE"
                            }
                        ]

                        delegate: Rectangle {
                            readonly property bool selected: appTheme.themeMode === modelData.mode

                            width: themeCardColumn.width
                            height: units.gu(8)
                            radius: units.gu(1.5)
                            color: selected ? appTheme.surfaceSelectedColor : appTheme.backgroundColor
                            border.color: selected ? appTheme.accentColor : appTheme.surfaceBorderColor
                            border.width: selected ? units.dp(2) : units.dp(1)

                            MouseArea {
                                anchors.fill: parent
                                onClicked: appTheme.setThemeMode(modelData.mode)
                            }

                            Row {
                                anchors {
                                    fill: parent
                                    leftMargin: units.gu(1.8)
                                    rightMargin: units.gu(1.8)
                                }
                                spacing: units.gu(1.8)

                                Rectangle {
                                    width: units.gu(4)
                                    height: units.gu(4)
                                    radius: width / 2
                                    anchors.verticalCenter: parent.verticalCenter
                                    color: modelData.bgSwatch
                                    border.color: appTheme.surfaceBorderColor
                                    border.width: units.dp(1)

                                    Rectangle {
                                        width: units.gu(1.6)
                                        height: units.gu(1.6)
                                        radius: width / 2
                                        anchors.centerIn: parent
                                        color: modelData.accentSwatch
                                    }
                                }

                                Column {
                                    width: parent.width - units.gu(9.5)
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: units.gu(0.3)

                                    Label {
                                        width: parent.width
                                        text: modelData.label
                                        color: appTheme.textPrimaryColor
                                        font.pixelSize: units.gu(1.9)
                                        font.bold: selected
                                        elide: Text.ElideRight
                                    }

                                    Label {
                                        width: parent.width
                                        text: modelData.description
                                        color: appTheme.textSecondaryColor
                                        font.pixelSize: units.gu(1.4)
                                        elide: Text.ElideRight
                                    }
                                }

                                Label {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: selected ? "✓" : ""
                                    color: appTheme.accentColor
                                    font.pixelSize: units.gu(2.4)
                                    font.bold: true
                                }
                            }
                        }
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: units.gu(0.1)
                color: appTheme.dividerColor
            }

            Label {
                text: i18n.tr("General")
                color: appTheme.textPrimaryColor
                font.pixelSize: units.gu(2.5)
                font.bold: true
            }

            Rectangle {
                width: parent.width
                height: units.gu(8)
                radius: units.gu(2)
                color: appTheme.surfaceColor
                border.color: appTheme.surfaceBorderColor

                Label {
                    anchors {
                        left: parent.left
                        leftMargin: units.gu(2)
                        verticalCenter: parent.verticalCenter
                    }

                    text: i18n.tr("Auto connect")
                    color: appTheme.textPrimaryColor
                    font.pixelSize: units.gu(2)
                }

                Switch {
                    id: autoConnect

                    anchors {
                        right: parent.right
                        rightMargin: units.gu(2)
                        verticalCenter: parent.verticalCenter
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: units.gu(0.1)
                color: appTheme.dividerColor
            }

            Label {
                text: i18n.tr("Device preferences")
                color: appTheme.textPrimaryColor
                font.pixelSize: units.gu(2.5)
                font.bold: true
            }

            Rectangle {
                width: parent.width
                height: units.gu(17)
                radius: units.gu(2)
                color: appTheme.surfaceColor
                border.color: appTheme.surfaceBorderColor

                Column {
                    anchors {
                        fill: parent
                        margins: units.gu(2)
                    }

                    spacing: units.gu(2)

                    Label {
                        text: i18n.tr("Default intensity")
                        color: appTheme.textPrimaryColor
                        font.pixelSize: units.gu(2)
                    }

                    Slider {
                        id: intensitySlider

                        width: parent.width
                        minimumValue: 0
                        maximumValue: 20
                        value: 10
                    }

                    Label {
                        text: i18n.tr("Intensity: ") +
                              Math.round(intensitySlider.value) + " / 20"
                        color: appTheme.accentColor
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: units.gu(17)
                radius: units.gu(2)
                color: appTheme.surfaceColor
                border.color: appTheme.surfaceBorderColor

                Column {
                    anchors {
                        fill: parent
                        margins: units.gu(2)
                    }

                    spacing: units.gu(2)

                    Label {
                        text: i18n.tr("Default duration")
                        color: appTheme.textPrimaryColor
                        font.pixelSize: units.gu(2)
                    }

                    Slider {
                        id: durationSlider

                        width: parent.width
                        minimumValue: 1
                        maximumValue: 60
                        value: 10
                    }

                    Label {
                        text: Math.round(durationSlider.value) +
                              i18n.tr(" minutes")
                        color: appTheme.accentColor
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: units.gu(0.1)
                color: appTheme.dividerColor
            }

            Label {
                text: i18n.tr("Application")
                color: appTheme.textPrimaryColor
                font.pixelSize: units.gu(2.5)
                font.bold: true
            }

            Label {
                text: i18n.tr("Version %1").arg(Qt.application.version)
                color: appTheme.textSecondaryColor
                font.pixelSize: units.gu(1.8)
            }
        }
    }
}
