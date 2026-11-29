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

MainView {
    id: root

    property alias appPageStack: pageStack

    objectName: "mainView"
    applicationName: "ulovense.ivoxavier"

    width: units.gu(45)
    height: units.gu(75)

    theme.name: appTheme.lomiriThemeName
    backgroundColor: appTheme.backgroundColor

    PageStack {
        id: pageStack
        anchors.fill: parent
    }

    Item {
        id: splashScreen

        anchors.fill: parent
        z: 100

        Rectangle {
            anchors.fill: parent
            color: appTheme.backgroundColor
        }

        Column {
            anchors.centerIn: parent
            spacing: units.gu(3)

            Image {
                id: logo

                source: "qrc:/assets/logo.svg"

                width: units.gu(20)
                height: units.gu(20)

                fillMode: Image.PreserveAspectFit
                smooth: true

                opacity: 0
                scale: 0.65

                SequentialAnimation {
                    running: true

                    ParallelAnimation {
                        NumberAnimation {
                            target: logo
                            property: "opacity"
                            from: 0
                            to: 1
                            duration: 900
                            easing.type: Easing.OutCubic
                        }

                        NumberAnimation {
                            target: logo
                            property: "scale"
                            from: 0.65
                            to: 1
                            duration: 900
                            easing.type: Easing.OutBack
                        }
                    }
                }
            }

            Label {
                id: appName

                text: "uLovense"
                color: appTheme.textPrimaryColor

                font.pixelSize: units.gu(4)
                font.bold: true

                anchors.horizontalCenter: parent.horizontalCenter

                opacity: 0

                SequentialAnimation {
                    running: true

                    PauseAnimation {
                        duration: 350
                    }

                    NumberAnimation {
                        target: appName
                        property: "opacity"
                        from: 0
                        to: 1
                        duration: 800
                    }
                }
            }

            Label {
                text: i18n.tr("YOUR DEVICE. YOUR CONTROL.")
                color: appTheme.textSecondaryColor

                font.pixelSize: units.gu(1.4)
                font.letterSpacing: units.gu(0.25)

                anchors.horizontalCenter: parent.horizontalCenter

                opacity: 0.85
            }
        }

        // Loading indicator
        Rectangle {
            id: loadingBackground

            width: units.gu(12)
            height: units.gu(0.4)

            radius: height / 2
            color: appTheme.loadingTrackColor

            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: units.gu(12)

            Rectangle {
                id: loadingBar

                width: 0
                height: parent.height
                radius: parent.radius

                color: appTheme.accentColor

                NumberAnimation {
                    target: loadingBar
                    property: "width"
                    from: 0
                    to: loadingBackground.width
                    duration: 1900
                    running: true
                    easing.type: Easing.InOutCubic
                }
            }
        }

        Timer {
            interval: 2100
            running: true
            repeat: false

            onTriggered: {
                pageStack.push(Qt.resolvedUrl("qrc:/MenuPage.qml"))
                splashFade.start()
            }
        }

        NumberAnimation {
            id: splashFade

            target: splashScreen
            property: "opacity"

            from: 1
            to: 0

            duration: 450

            onStopped: {
                splashScreen.visible = false
            }
        }
    }
}
