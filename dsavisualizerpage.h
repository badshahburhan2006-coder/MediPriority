#ifndef DSAVISUALIZERPAGE_H
#define DSAVISUALIZERPAGE_H

#include <QWidget>
#include <QColor>
#include <QPointF>
#include <QStringList>

#include "patientmanager.h"

class QTabBar;
class QLabel;
class QGraphicsScene;
class QGraphicsView;

class DSAVisualizerPage : public QWidget
{
    Q_OBJECT

public:
    explicit DSAVisualizerPage(
        PatientManager *manager,
        QWidget *parent = nullptr
        );

    void refreshData();
    void setDarkMode(bool enabled);

private:
    PatientManager *patientManager;

    QTabBar *tabs;
    QLabel *descriptionLabel;

    QGraphicsScene *scene;
    QGraphicsView *view;

    bool darkMode = false;

    void setupUI();

    void drawHeap();
    void drawLinkedList();
    void drawQueue();
    void drawStack();
    void drawHashTable();
    void drawBST();
    void drawMergeSort();

    void drawNode(
        const QPointF &center,
        const QString &title,
        const QString &subtitle,
        const QColor &color
        );

    void drawArrow(
        const QPointF &from,
        const QPointF &to
        );

    void drawLabel(
        qreal x,
        qreal y,
        const QString &text
        );

    void drawEmpty(const QString &message);

    void drawRow(
        const QStringList &titles,
        const QStringList &subtitles,
        qreal y,
        const QColor &color
        );

    QColor textColor() const;
    QColor backgroundColor() const;
    QColor priorityColor(int priority) const;
};

#endif