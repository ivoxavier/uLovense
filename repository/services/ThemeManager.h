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



#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>
#include <QColor>
#include <QString>

class ThemeManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString themeMode READ themeMode WRITE setThemeMode NOTIFY themeChanged)
    Q_PROPERTY(QString lomiriThemeName READ lomiriThemeName NOTIFY themeChanged)
    Q_PROPERTY(bool isLight READ isLight NOTIFY themeChanged)

    Q_PROPERTY(QColor backgroundColor READ backgroundColor NOTIFY themeChanged)
    Q_PROPERTY(QColor surfaceColor READ surfaceColor NOTIFY themeChanged)
    Q_PROPERTY(QColor surfaceSelectedColor READ surfaceSelectedColor NOTIFY themeChanged)
    Q_PROPERTY(QColor surfaceBorderColor READ surfaceBorderColor NOTIFY themeChanged)
    Q_PROPERTY(QColor dividerColor READ dividerColor NOTIFY themeChanged)
    Q_PROPERTY(QColor textPrimaryColor READ textPrimaryColor NOTIFY themeChanged)
    Q_PROPERTY(QColor textSecondaryColor READ textSecondaryColor NOTIFY themeChanged)
    Q_PROPERTY(QColor textMutedColor READ textMutedColor NOTIFY themeChanged)
    Q_PROPERTY(QColor accentColor READ accentColor NOTIFY themeChanged)
    Q_PROPERTY(QColor primaryButtonColor READ primaryButtonColor NOTIFY themeChanged)
    Q_PROPERTY(QColor secondaryButtonColor READ secondaryButtonColor NOTIFY themeChanged)
    Q_PROPERTY(QColor dangerButtonColor READ dangerButtonColor NOTIFY themeChanged)
    Q_PROPERTY(QColor statusConnectedColor READ statusConnectedColor NOTIFY themeChanged)
    Q_PROPERTY(QColor statusDisconnectedColor READ statusDisconnectedColor NOTIFY themeChanged)
    Q_PROPERTY(QColor statusWarningColor READ statusWarningColor NOTIFY themeChanged)
    Q_PROPERTY(QColor loadingTrackColor READ loadingTrackColor NOTIFY themeChanged)

public:
    explicit ThemeManager(QObject *parent = nullptr);

    QString themeMode() const;
    Q_INVOKABLE void setThemeMode(const QString &mode);

    QString lomiriThemeName() const;
    bool isLight() const;

    QColor backgroundColor() const;
    QColor surfaceColor() const;
    QColor surfaceSelectedColor() const;
    QColor surfaceBorderColor() const;
    QColor dividerColor() const;
    QColor textPrimaryColor() const;
    QColor textSecondaryColor() const;
    QColor textMutedColor() const;
    QColor accentColor() const;
    QColor primaryButtonColor() const;
    QColor secondaryButtonColor() const;
    QColor dangerButtonColor() const;
    QColor statusConnectedColor() const;
    QColor statusDisconnectedColor() const;
    QColor statusWarningColor() const;
    QColor loadingTrackColor() const;

signals:
    void themeChanged();

private:
    static QString normalizeMode(const QString &mode);

    QString m_themeMode;
};

#endif // THEMEMANAGER_H
