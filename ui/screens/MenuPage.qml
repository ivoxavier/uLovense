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
import QtQuick.Layouts 1.3

Page {
    id: menuScreen

    header: PageHeader {
        id: menuHeader
        title: i18n.tr("uLovense")
    }

    Rectangle {
        anchors.fill: parent
        color: appTheme.backgroundColor
    }

    ColumnLayout {
        anchors {
            top: menuHeader.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
            margins: units.gu(3)
        }

        spacing: units.gu(2)

        Label {
            text: i18n.tr("Welcome back")
            color: appTheme.textPrimaryColor
            font.pixelSize: units.gu(4)
            font.bold: true
            Layout.fillWidth: true
        }

        Label {
            text: i18n.tr("Your Lovense devices")
            color: appTheme.textSecondaryColor
            font.pixelSize: units.gu(2)
            Layout.fillWidth: true
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: units.gu(22)

            radius: units.gu(2)
            color: appTheme.surfaceColor
            border.color: appTheme.surfaceBorderColor

            Column {
                anchors.centerIn: parent
                spacing: units.gu(1.5)

                Label {
                    text: "♡"
                    color: bluetoothManager.connected ? appTheme.statusConnectedColor : appTheme.accentColor
                    font.pixelSize: units.gu(7)
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Label {
                    text: bluetoothManager.connected
                          ? bluetoothManager.connectedDeviceName
                          : i18n.tr("No device connected")
                    color: appTheme.textPrimaryColor
                    font.pixelSize: units.gu(2.2)
                    font.bold: bluetoothManager.connected
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Label {
                    text: bluetoothManager.connected
                          ? (i18n.tr("Connected") + (bluetoothManager.batteryLevel > 0 ? " • " + i18n.tr("Battery: ") + bluetoothManager.batteryLevel + "%" : ""))
                          : i18n.tr("Connect your Lovense device to begin")
                    color: bluetoothManager.connected ? appTheme.statusConnectedColor : appTheme.textSecondaryColor
                    font.pixelSize: units.gu(1.5)
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        Button {
            text: bluetoothManager.connected ? i18n.tr("Control device") : i18n.tr("Connect device")
            Layout.fillWidth: true
            color: appTheme.primaryButtonColor

            onClicked: {
                pageStack.push(Qt.resolvedUrl("DevicePage.qml"))
            }
        }

        Button {
            text: i18n.tr("Device settings")
            Layout.fillWidth: true
            color: appTheme.secondaryButtonColor

            onClicked: {
                pageStack.push(Qt.resolvedUrl("SettingsPage.qml"))
            }
        }

        Item {
            Layout.fillHeight: true
        }

        Label {
            text: i18n.tr("Version %1").arg(Qt.application.version)
            color: appTheme.textMutedColor
            font.pixelSize: units.gu(1.4)
            Layout.alignment: Qt.AlignHCenter
        }
    }
}
