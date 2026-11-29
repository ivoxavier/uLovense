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



#include "ThemeManager.h"

#include <QSettings>
#include <QDebug>

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
{
    QSettings settings;
    const QString saved = settings.value(QStringLiteral("appearance/themeMode"),
                                         QStringLiteral("default")).toString();
    m_themeMode = normalizeMode(saved);
    qInfo() << "[uLovense][Theme] Theme changed:" << m_themeMode;
}

QString ThemeManager::normalizeMode(const QString &mode)
{
    const QString lower = mode.trimmed().toLower();
    if (lower == QStringLiteral("dark") || lower == QStringLiteral("light")) {
        return lower;
    }
    return QStringLiteral("default");
}

QString ThemeManager::themeMode() const
{
    return m_themeMode;
}

void ThemeManager::setThemeMode(const QString &mode)
{
    const QString normalized = normalizeMode(mode);
    if (m_themeMode == normalized) {
        return;
    }

    m_themeMode = normalized;

    QSettings settings;
    settings.setValue(QStringLiteral("appearance/themeMode"), m_themeMode);
    settings.sync();

    qInfo() << "[uLovense][Theme] Theme changed to:" << m_themeMode;
    emit themeChanged();
}

QString ThemeManager::lomiriThemeName() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QStringLiteral("Lomiri.Components.Themes.Ambiance");
    }
    return QStringLiteral("Lomiri.Components.Themes.SuruDark");
}

bool ThemeManager::isLight() const
{
    return m_themeMode == QStringLiteral("light");
}

QColor ThemeManager::backgroundColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#F5F5F7"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#111111"));
    }
    return QColor(QStringLiteral("#101018"));
}

QColor ThemeManager::surfaceColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#FFFFFF"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#1E1E1E"));
    }
    return QColor(QStringLiteral("#1D1D2B"));
}

QColor ThemeManager::surfaceSelectedColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#F3E8FF"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#2A2A2A"));
    }
    return QColor(QStringLiteral("#2B2240"));
}

QColor ThemeManager::surfaceBorderColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#DCDCE4"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#333333"));
    }
    return QColor(QStringLiteral("#343044"));
}

QColor ThemeManager::dividerColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#E0E0E8"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#2E2E2E"));
    }
    return QColor(QStringLiteral("#343044"));
}

QColor ThemeManager::textPrimaryColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#1A1A24"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#F5F5F5"));
    }
    return QColor(QStringLiteral("#FFFFFF"));
}

QColor ThemeManager::textSecondaryColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#5C5C6E"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#A6A6A6"));
    }
    return QColor(QStringLiteral("#9999AA"));
}

QColor ThemeManager::textMutedColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#7D7D8E"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#7A7A7A"));
    }
    return QColor(QStringLiteral("#666677"));
}

QColor ThemeManager::accentColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#7E22CE"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#BB86FC"));
    }
    return QColor(QStringLiteral("#C879FF"));
}

QColor ThemeManager::primaryButtonColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#7E22CE"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#7C3AED"));
    }
    return QColor(QStringLiteral("#963FE0"));
}

QColor ThemeManager::secondaryButtonColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#4B4B5C"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#2C2C2C"));
    }
    return QColor(QStringLiteral("#292638"));
}

QColor ThemeManager::dangerButtonColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#C62828"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#C62828"));
    }
    return QColor(QStringLiteral("#B83250"));
}

QColor ThemeManager::statusConnectedColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#15803D"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#4ADE80"));
    }
    return QColor(QStringLiteral("#55DD99"));
}

QColor ThemeManager::statusDisconnectedColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#DC2626"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#F87171"));
    }
    return QColor(QStringLiteral("#FF6677"));
}

QColor ThemeManager::statusWarningColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#B45309"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#FBBF24"));
    }
    return QColor(QStringLiteral("#FFBB66"));
}

QColor ThemeManager::loadingTrackColor() const
{
    if (m_themeMode == QStringLiteral("light")) {
        return QColor(QStringLiteral("#DDDDE6"));
    }
    if (m_themeMode == QStringLiteral("dark")) {
        return QColor(QStringLiteral("#2B2B2B"));
    }
    return QColor(QStringLiteral("#30303D"));
}
