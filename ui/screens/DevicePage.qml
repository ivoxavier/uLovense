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
    id: devicePage

    header: PageHeader {
        id: deviceHeader
        title: i18n.tr("My Device")
    }

    property bool connected: bluetoothManager.connected
    property bool connecting: bluetoothManager.connecting
    property int batteryLevel: bluetoothManager.batteryLevel
    property string scanStatus: bluetoothManager.connected
                                ? i18n.tr("Connected to ") + bluetoothManager.connectedDeviceName
                                : i18n.tr("Bluetooth not scanned")

    ListModel {
        id: devicesModel
    }

    Connections {
        target: bluetoothManager

        onScanningChanged: {
            if (bluetoothManager.scanning) {
                devicePage.scanStatus = i18n.tr("Searching for Lovense devices...")
                console.log("[uLovense][QML] BLE scan started")
            }
        }

        onConnectingChanged: {
            if (bluetoothManager.connecting) {
                devicePage.scanStatus = i18n.tr("Connecting to Lovense device...")
            }
        }

        onConnectedChanged: {
            if (bluetoothManager.connected) {
                devicePage.scanStatus = i18n.tr("Connected to ") + bluetoothManager.connectedDeviceName
                console.log("[uLovense][QML] Connected to:", bluetoothManager.connectedDeviceName)
            } else {
                vibrationDebounceTimer.stop()
                vibrationSlider.value = 0
                if (!bluetoothManager.connecting && !bluetoothManager.scanning) {
                    devicePage.scanStatus = i18n.tr("Disconnected")
                }
            }
        }

        onDeviceFound: {
            console.log("[uLovense][QML] Lovense device:", name, address, lowEnergy)

            var displayName = name.length > 0 ? name : i18n.tr("Lovense device")
            var exists = false

            for (var i = 0; i < devicesModel.count; i++) {
                if (devicesModel.get(i).address === address) {
                    devicesModel.setProperty(i, "name", displayName)
                    devicesModel.setProperty(i, "lowEnergy", lowEnergy)
                    exists = true
                    break
                }
            }

            if (!exists) {
                devicesModel.append({
                    "name": displayName,
                    "address": address,
                    "lowEnergy": lowEnergy
                })
            }
        }

        onScanFinished: {
            if (!bluetoothManager.connecting && !bluetoothManager.connected) {
                devicePage.scanStatus = devicesModel.count > 0
                        ? i18n.tr("Search completed")
                        : i18n.tr("No Lovense devices found")
            }
            console.log("[uLovense][QML] BLE scan completed. Count:", devicesModel.count)
        }

        onScanError: {
            devicePage.scanStatus = i18n.tr("Bluetooth error: ") + message
            console.warn("[uLovense][QML] BLE scan error:", message)
        }

        onDeviceError: {
            devicePage.scanStatus = i18n.tr("Connection error: ") + message
            console.warn("[uLovense][QML] BLE device error:", message)
        }
    }

    Timer {
        id: vibrationDebounceTimer
        interval: 120
        repeat: false
        onTriggered: {
            if (devicePage.connected) {
                bluetoothManager.setVibration(Math.round(vibrationSlider.value))
            }
        }
    }

    Component.onCompleted: {
        console.log("[uLovense][QML] DevicePage loaded")
    }

    Rectangle {
        anchors.fill: parent
        color: appTheme.backgroundColor
    }

    Flickable {
        anchors {
            top: deviceHeader.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        contentHeight: deviceColumn.height + units.gu(6)
        clip: true

        Column {
            id: deviceColumn

            anchors {
                left: parent.left
                right: parent.right
                top: parent.top
                margins: units.gu(3)
            }

            spacing: units.gu(3)

            Label {
                text: i18n.tr("My Lovense Device")
                color: appTheme.textPrimaryColor
                font.pixelSize: units.gu(3)
                font.bold: true
            }

            Rectangle {
                width: parent.width
                height: units.gu(22)
                radius: units.gu(2)
                color: appTheme.surfaceColor
                border.color: appTheme.surfaceBorderColor

                Column {
                    anchors.centerIn: parent
                    spacing: units.gu(1)

                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "♡"
                        color: connected ? appTheme.statusConnectedColor : appTheme.accentColor
                        font.pixelSize: units.gu(8)
                    }

                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: connected
                              ? bluetoothManager.connectedDeviceName
                              : i18n.tr("Lovense")
                        color: appTheme.textPrimaryColor
                        font.pixelSize: units.gu(2.5)
                        font.bold: true
                    }

                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: connected
                              ? i18n.tr("Connected")
                              : (connecting ? i18n.tr("Connecting...") : i18n.tr("Not connected"))
                        color: connected
                               ? appTheme.statusConnectedColor
                               : (connecting ? appTheme.statusWarningColor : appTheme.statusDisconnectedColor)
                    }

                    Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        visible: connected
                        text: i18n.tr("Battery: ") + batteryLevel + "%"
                        color: appTheme.textSecondaryColor
                    }
                }
            }

            Button {
                width: parent.width
                visible: connected || connecting
                text: connected ? i18n.tr("Disconnect") : i18n.tr("Cancel connection")
                color: appTheme.dangerButtonColor

                onClicked: {
                    vibrationDebounceTimer.stop()
                    vibrationSlider.value = 0
                    bluetoothManager.disconnectDevice()
                }
            }

            Label {
                text: i18n.tr("Bluetooth discovery")
                color: appTheme.textPrimaryColor
                font.bold: true
                font.pixelSize: units.gu(2.2)
            }

            Button {
                width: parent.width
                text: bluetoothManager.scanning
                      ? i18n.tr("Searching...")
                      : i18n.tr("Search for Lovense devices")
                color: appTheme.primaryButtonColor
                enabled: !bluetoothManager.scanning && !connecting

                onClicked: {
                    devicesModel.clear()
                    devicePage.scanStatus = i18n.tr("Starting search...")
                    console.log("[uLovense][QML] Requesting BLE scan")
                    bluetoothManager.startScan()
                }
            }

            Button {
                width: parent.width
                text: i18n.tr("Stop search")
                color: appTheme.secondaryButtonColor
                enabled: bluetoothManager.scanning

                onClicked: {
                    console.log("[uLovense][QML] Requesting scan stop")
                    bluetoothManager.stopScan()
                }
            }

            Label {
                width: parent.width
                wrapMode: Text.WordWrap
                text: scanStatus
                color: appTheme.accentColor
                font.pixelSize: units.gu(1.7)
            }

            Label {
                text: i18n.tr("Lovense devices found: ") + devicesModel.count
                color: appTheme.textPrimaryColor
                font.bold: true
            }

            Repeater {
                model: devicesModel

                delegate: Rectangle {
                    readonly property bool isThisConnected: connected && bluetoothManager.connectedDeviceAddress === address

                    width: deviceColumn.width
                    height: units.gu(11)
                    radius: units.gu(1)
                    color: isThisConnected ? appTheme.surfaceSelectedColor : appTheme.surfaceColor
                    border.color: isThisConnected ? appTheme.accentColor : appTheme.surfaceBorderColor
                    border.width: isThisConnected ? units.dp(2) : units.dp(1)
                    opacity: connecting ? 0.6 : 1.0

                    MouseArea {
                        anchors.fill: parent
                        enabled: !connecting && !isThisConnected
                        onClicked: {
                            console.log("[uLovense][QML] Connecting to:", address)
                            devicePage.scanStatus = i18n.tr("Connecting to ") + name + "..."
                            bluetoothManager.connectToAddress(address)
                        }
                    }

                    Column {
                        anchors {
                            fill: parent
                            margins: units.gu(1.5)
                        }

                        spacing: units.gu(0.5)

                        Label {
                            width: parent.width
                            text: name
                            color: appTheme.textPrimaryColor
                            font.bold: true
                            elide: Text.ElideRight
                        }

                        Label {
                            width: parent.width
                            text: address
                            color: appTheme.textSecondaryColor
                            font.pixelSize: units.gu(1.5)
                        }

                        Label {
                            text: isThisConnected
                                  ? i18n.tr("Connected")
                                  : (lowEnergy ? "Bluetooth LE • Lovense" : "Bluetooth Classic")
                            color: isThisConnected
                                   ? appTheme.statusConnectedColor
                                   : (lowEnergy ? appTheme.statusConnectedColor : appTheme.statusWarningColor)
                            font.pixelSize: units.gu(1.5)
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
                text: i18n.tr("Vibration intensity")
                color: appTheme.textPrimaryColor
                font.bold: true
                font.pixelSize: units.gu(2.2)
            }

            Slider {
                id: vibrationSlider
                width: parent.width
                minimumValue: 0
                maximumValue: 20
                value: 0
                enabled: connected

                onValueChanged: {
                    if (devicePage.connected) {
                        vibrationDebounceTimer.restart()
                    }
                }
            }

            Label {
                text: Math.round(vibrationSlider.value) + " / 20"
                color: appTheme.accentColor
                font.pixelSize: units.gu(2)
            }

            Button {
                width: parent.width
                text: i18n.tr("Stop")
                color: appTheme.dangerButtonColor
                enabled: connected

                onClicked: {
                    vibrationDebounceTimer.stop()
                    vibrationSlider.value = 0
                    bluetoothManager.stopVibration()
                    console.log("[uLovense][QML] Stop clicked")
                }
            }

            Label {
                width: parent.width
                wrapMode: Text.WordWrap
                text: i18n.tr("Device controls will become available after connecting to your Lovense device.")
                color: appTheme.textMutedColor
                font.pixelSize: units.gu(1.5)
            }
        }
    }
}
