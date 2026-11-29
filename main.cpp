#include <QGuiApplication>
#include <QCoreApplication>
#include <QUrl>
#include <QString>
#include <QQuickView>
#include <QQmlContext>
#include <QDebug>
#include "git_tag.h"
#include "repository/services/BluetoothManager.h"
#include "repository/services/ThemeManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName("ulovense.ivoxavier");
    app.setApplicationName("ulovense.ivoxavier");

    QCoreApplication::setApplicationVersion(QStringLiteral(BUILD_VERSION));

    BluetoothManager bluetoothManager;
    ThemeManager themeManager;

    QQuickView view;

    view.rootContext()->setContextProperty(
        "bluetoothManager",
        &bluetoothManager
        );
    view.rootContext()->setContextProperty(
        "appTheme",
        &themeManager
        );

    view.setSource(QUrl("qrc:/Main.qml"));
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    view.show();

    return app.exec();
}
