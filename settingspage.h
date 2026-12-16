#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QWidget>

class QCheckBox;
class QLabel;

class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPage(
        QWidget *parent = nullptr
        );

    void setPreferences(
        bool darkMode,
        bool autoSave
        );

    void setStorageInfo(
        const QString &path,
        bool fileExists,
        const QString &message
        );

signals:
    void darkModeChanged(bool enabled);
    void autoSaveChanged(bool enabled);

    void saveRequested();
    void reloadRequested();
    void backupRequested();

private:
    QCheckBox *darkModeCheck;
    QCheckBox *autoSaveCheck;

    QLabel *storagePathLabel;
    QLabel *storageStatusLabel;
    QLabel *messageLabel;

    void setupUI();
};

#endif