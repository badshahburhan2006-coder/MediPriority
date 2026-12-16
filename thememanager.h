
#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QString>
#include <QColor>

class ThemeManager
{
public:

    static QString getStyleSheet(bool darkMode);

    static QColor backgroundColor(bool darkMode);

    static QColor cardColor(bool darkMode);

    static QColor textColor(bool darkMode);

    static QColor secondaryTextColor(bool darkMode);

    static QColor borderColor(bool darkMode);

    static QColor primaryColor();

    static QColor successColor();

    static QColor warningColor();

    static QColor dangerColor();

    static QColor infoColor();
};

#endif
