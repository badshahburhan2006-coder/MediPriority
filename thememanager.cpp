
#include "thememanager.h"

// Application Colors

QColor ThemeManager::backgroundColor(bool darkMode)
{
    return QColor(darkMode ? "#0f172a" : "#f1f5f9");
}

QColor ThemeManager::cardColor(bool darkMode)
{
    return QColor(darkMode ? "#1e293b" : "#ffffff");
}

QColor ThemeManager::textColor(bool darkMode)
{
    return QColor(darkMode ? "#f1f5f9" : "#0f172a");
}

QColor ThemeManager::secondaryTextColor(bool darkMode)
{
    return QColor(darkMode ? "#94a3b8" : "#64748b");
}

QColor ThemeManager::borderColor(bool darkMode)
{
    return QColor(darkMode ? "#334155" : "#e2e8f0");
}

QColor ThemeManager::primaryColor()
{
    return QColor("#0d9488");
}

QColor ThemeManager::successColor()
{
    return QColor("#16a34a");
}

QColor ThemeManager::warningColor()
{
    return QColor("#d97706");
}

QColor ThemeManager::dangerColor()
{
    return QColor("#dc2626");
}

QColor ThemeManager::infoColor()
{
    return QColor("#2563eb");
}

// Complete Application Style Sheet

QString ThemeManager::getStyleSheet(bool darkMode)
{
    QString background = backgroundColor(darkMode).name();
    QString card = cardColor(darkMode).name();
    QString text = textColor(darkMode).name();
    QString secondary = secondaryTextColor(darkMode).name();
    QString border = borderColor(darkMode).name();

    QString hover = darkMode ? "#334155" : "#f1f5f9";

    QString inputBackground =
        darkMode ? "#0f172a" : "#ffffff";

    QString alternateRow =
        darkMode ? "#243247" : "#f8fafc";

    QString style;

    // Global Application Styling

    style += QString(R"(
        QWidget {
            font-family: "Segoe UI";
            font-size: 13px;
            color: %1;
        }

        QMainWindow {
            background-color: %2;
        }

        QWidget#mainContent {
            background-color: %2;
        }

        QWidget#pageContainer {
            background-color: %2;
        }

        QLabel {
            background-color: transparent;
        }
    )").arg(text, background);

    // Sidebar

    style += R"(
        QFrame#sidebar {
            background-color: #0f172a;
            border: none;
        }

        QLabel#brandTitle {
            color: #ffffff;
            font-size: 24px;
            font-weight: bold;
        }

        QLabel#brandSubtitle {
            color: #94a3b8;
            font-size: 11px;
        }

        QLabel#menuTitle {
            color: #94a3b8;
            font-size: 11px;
            font-weight: bold;
        }

        QLabel#sidebarFooter {
            color: #94a3b8;
            font-size: 11px;
        }

        QPushButton#navButton {
            background-color: transparent;
            color: #cbd5e1;
            border: none;
            border-radius: 8px;
            padding: 13px 16px;
            text-align: left;
            font-size: 13px;
            font-weight: 500;
        }

        QPushButton#navButton:hover {
            background-color: #1e293b;
            color: #ffffff;
        }

        QPushButton#navButton:checked {
            background-color: #0d9488;
            color: #ffffff;
            font-weight: bold;
        }
    )";

    // Header and Page Titles

    style += QString(R"(
        QFrame#topBar {
            background-color: %1;
            border: none;
            border-bottom: 1px solid %2;
        }

        QLabel#pageTitle {
            color: %3;
            font-size: 27px;
            font-weight: bold;
        }

        QLabel#pageSubtitle {
            color: %4;
            font-size: 13px;
        }

        QLabel#sectionTitle {
            color: %3;
            font-size: 17px;
            font-weight: bold;
        }

        QLabel#secondaryText {
            color: %4;
            font-size: 12px;
        }
    )").arg(card, border, text, secondary);

    // Dashboard Cards

    style += QString(R"(
        QFrame#card {
            background-color: %1;
            border: 1px solid %2;
            border-radius: 12px;
        }

        QFrame#statCard {
            background-color: %1;
            border: 1px solid %2;
            border-radius: 12px;
        }

        QLabel#statTitle {
            color: %3;
            font-size: 13px;
            font-weight: 500;
        }

        QLabel#statValue {
            font-size: 32px;
            font-weight: bold;
        }

        QLabel#statDescription {
            color: %3;
            font-size: 11px;
        }
    )").arg(card, border, secondary);

    // Primary Buttons

    style += R"(
        QPushButton {
            background-color: #0d9488;
            color: #ffffff;
            border: none;
            border-radius: 8px;
            padding: 10px 18px;
            font-size: 13px;
            font-weight: 600;
            min-height: 18px;
        }

        QPushButton:hover {
            background-color: #0f766e;
        }

        QPushButton:pressed {
            background-color: #115e59;
        }

        QPushButton:disabled {
            background-color: #64748b;
            color: #e2e8f0;
        }

        QPushButton#dangerButton {
            background-color: #dc2626;
            color: #ffffff;
        }

        QPushButton#dangerButton:hover {
            background-color: #b91c1c;
        }

        QPushButton#successButton {
            background-color: #16a34a;
            color: #ffffff;
        }

        QPushButton#successButton:hover {
            background-color: #15803d;
        }

        QPushButton#warningButton {
            background-color: #d97706;
            color: #ffffff;
        }

        QPushButton#warningButton:hover {
            background-color: #b45309;
        }

        QPushButton#infoButton {
            background-color: #2563eb;
            color: #ffffff;
        }

        QPushButton#infoButton:hover {
            background-color: #1d4ed8;
        }
    )";

    // Secondary Buttons

    style += QString(R"(
        QPushButton#secondaryButton,
        QPushButton#themeButton {
            background-color: %1;
            color: %2;
            border: 1px solid %3;
            border-radius: 8px;
            padding: 10px 16px;
        }

        QPushButton#secondaryButton:hover,
        QPushButton#themeButton:hover {
            background-color: %4;
        }
    )").arg(card, text, border, hover);

    // Input Fields

    style += QString(R"(
        QLineEdit,
        QTextEdit,
        QPlainTextEdit,
        QSpinBox,
        QDoubleSpinBox,
        QComboBox,
        QDateEdit {
            background-color: %1;
            color: %2;
            border: 1px solid %3;
            border-radius: 8px;
            padding: 10px 12px;
            selection-background-color: #0d9488;
            selection-color: #ffffff;
        }

        QLineEdit:focus,
        QTextEdit:focus,
        QPlainTextEdit:focus,
        QSpinBox:focus,
        QDoubleSpinBox:focus,
        QComboBox:focus,
        QDateEdit:focus {
            border: 1px solid #0d9488;
        }

        QComboBox {
            min-height: 18px;
        }

        QComboBox::drop-down {
            border: none;
            width: 28px;
        }

        QComboBox QAbstractItemView {
            background-color: %1;
            color: %2;
            border: 1px solid %3;
            selection-background-color: #0d9488;
            selection-color: #ffffff;
            outline: none;
        }

        QLabel#formLabel {
            color: %2;
            font-size: 13px;
            font-weight: 600;
        }
    )").arg(inputBackground, text, border);

    // Tables

    style += QString(R"(
        QTableWidget,
        QTableView {
            background-color: %1;
            alternate-background-color: %2;
            color: %3;
            border: 1px solid %4;
            border-radius: 8px;
            gridline-color: %4;
            selection-background-color: #0d9488;
            selection-color: #ffffff;
            outline: none;
        }

        QTableWidget::item,
        QTableView::item {
            padding: 8px;
        }

        QHeaderView::section {
            background-color: %2;
            color: %3;
            border: none;
            border-bottom: 1px solid %4;
            padding: 12px 8px;
            font-size: 12px;
            font-weight: bold;
        }

        QTableCornerButton::section {
            background-color: %2;
            border: none;
        }
    )").arg(card, alternateRow, text, border);

    // Scroll Areas

    style += QString(R"(
        QScrollArea {
            background-color: transparent;
            border: none;
        }

        QScrollBar:vertical {
            background-color: %1;
            width: 9px;
            margin: 0px;
            border-radius: 4px;
        }

        QScrollBar::handle:vertical {
            background-color: %2;
            min-height: 30px;
            border-radius: 4px;
        }

        QScrollBar::handle:vertical:hover {
            background-color: #0d9488;
        }

        QScrollBar:horizontal {
            background-color: %1;
            height: 9px;
            margin: 0px;
            border-radius: 4px;
        }

        QScrollBar::handle:horizontal {
            background-color: %2;
            min-width: 30px;
            border-radius: 4px;
        }

        QScrollBar::handle:horizontal:hover {
            background-color: #0d9488;
        }

        QScrollBar::add-line,
        QScrollBar::sub-line {
            width: 0px;
            height: 0px;
        }

        QScrollBar::add-page,
        QScrollBar::sub-page {
            background: transparent;
        }
    )").arg(background, border);

    // Tabs

    style += QString(R"(
        QTabWidget::pane {
            background-color: %1;
            border: 1px solid %2;
            border-radius: 8px;
        }

        QTabBar::tab {
            background-color: %1;
            color: %3;
            padding: 12px 18px;
            border: none;
            margin-right: 4px;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }

        QTabBar::tab:selected {
            background-color: #0d9488;
            color: #ffffff;
        }

        QTabBar::tab:!selected:hover {
            background-color: %4;
        }
    )").arg(card, border, text, hover);

    // Dialogs and Tooltips

    style += QString(R"(
        QDialog,
        QMessageBox {
            background-color: %1;
            color: %2;
        }

        QToolTip {
            background-color: #0f172a;
            color: #ffffff;
            border: 1px solid #334155;
            padding: 6px;
            font-size: 12px;
        }

        QStatusBar {
            background-color: %1;
            color: %2;
            border-top: 1px solid %3;
        }

        QGroupBox {
            background-color: %1;
            color: %2;
            border: 1px solid %3;
            border-radius: 8px;
            margin-top: 14px;
            padding: 14px;
            font-weight: bold;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0px 5px;
        }
    )").arg(card, text, border);

    // Progress Bars

    style += QString(R"(
        QProgressBar {
            background-color: %1;
            color: %2;
            border: none;
            border-radius: 6px;
            text-align: center;
            min-height: 12px;
        }

        QProgressBar::chunk {
            background-color: #0d9488;
            border-radius: 6px;
        }
    )").arg(border, text);

    return style;
}
