#include "dsavisualizerpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabBar>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QPainter>
#include <QFontMetrics>
#include <QPolygonF>
#include <QLineF>
#include <QHash>
#include <functional>

namespace
{
constexpr qreal NODE_WIDTH = 150;
constexpr qreal NODE_HEIGHT = 64;
constexpr qreal NODE_SPACING = 180;
}

DSAVisualizerPage::DSAVisualizerPage(
    PatientManager *manager,
    QWidget *parent
    )
    : QWidget(parent),
    patientManager(manager)
{
    setupUI();
    setDarkMode(false);
}

void DSAVisualizerPage::setupUI()
{
    setObjectName("pageContainer");

    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    QHBoxLayout *header = new QHBoxLayout;

    QLabel *heading = new QLabel(
        "Live Data Structures"
        );

    heading->setObjectName("sectionTitle");

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    refreshButton->setCursor(Qt::PointingHandCursor);

    header->addWidget(heading);
    header->addStretch();
    header->addWidget(refreshButton);

    layout->addLayout(header);

    tabs = new QTabBar(this);

    tabs->addTab("Max Heap");
    tabs->addTab("Linked List");
    tabs->addTab("Queue");
    tabs->addTab("Stack");
    tabs->addTab("Hash Table");
    tabs->addTab("BST");
    tabs->addTab("Merge Sort");

    tabs->setExpanding(false);
    tabs->setUsesScrollButtons(true);
    tabs->setDrawBase(false);

    layout->addWidget(tabs);

    descriptionLabel = new QLabel(this);

    descriptionLabel->setObjectName("secondaryText");
    descriptionLabel->setWordWrap(true);

    layout->addWidget(descriptionLabel);

    scene = new QGraphicsScene(this);

    view = new QGraphicsView(scene, this);

    view->setRenderHints(
        QPainter::Antialiasing |
        QPainter::TextAntialiasing
        );

    view->setFrameShape(QFrame::NoFrame);

    view->setAlignment(
        Qt::AlignLeft | Qt::AlignTop
        );

    view->setDragMode(
        QGraphicsView::ScrollHandDrag
        );

    layout->addWidget(view, 1);

    QLabel *hint = new QLabel(
        "Scroll or drag to explore large structures. "
        "Hover over a node to see its full details."
        );

    hint->setObjectName("secondaryText");
    hint->setWordWrap(true);

    layout->addWidget(hint);

    connect(
        tabs,
        &QTabBar::currentChanged,
        this,
        [this]()
        {
            refreshData();
        }
        );

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &DSAVisualizerPage::refreshData
        );
}

QColor DSAVisualizerPage::textColor() const
{
    return QColor(
        darkMode ? "#E2E8F0" : "#1E293B"
        );
}

QColor DSAVisualizerPage::backgroundColor() const
{
    return QColor(
        darkMode ? "#0F172A" : "#F1F5F9"
        );
}

QColor DSAVisualizerPage::priorityColor(
    int priority
    ) const
{
    switch (priority)
    {
    case 5: return QColor("#EF4444");
    case 4: return QColor("#F97316");
    case 3: return QColor("#EAB308");
    case 2: return QColor("#3B82F6");
    default: return QColor("#10B981");
    }
}

void DSAVisualizerPage::setDarkMode(bool enabled)
{
    darkMode = enabled;

    tabs->setStyleSheet(
        QString(
            "QTabBar::tab {"
            "background: %1;"
            "color: %2;"
            "padding: 12px 16px;"
            "margin-right: 4px;"
            "border-radius: 7px;"
            "}"
            "QTabBar::tab:selected {"
            "background: #2563EB;"
            "color: white;"
            "font-weight: bold;"
            "}"
            ).arg(
                darkMode ? "#1E293B" : "#E2E8F0",
                darkMode ? "#E2E8F0" : "#334155"
                )
        );

    refreshData();
}

void DSAVisualizerPage::refreshData()
{
    scene->clear();

    scene->setBackgroundBrush(
        backgroundColor()
        );

    view->setBackgroundBrush(
        backgroundColor()
        );

    switch (tabs->currentIndex())
    {
    case 0: drawHeap(); break;
    case 1: drawLinkedList(); break;
    case 2: drawQueue(); break;
    case 3: drawStack(); break;
    case 4: drawHashTable(); break;
    case 5: drawBST(); break;
    case 6: drawMergeSort(); break;
    }

    scene->setSceneRect(
        scene->itemsBoundingRect().adjusted(
            -20, -20, 20, 20
            )
        );

    view->resetTransform();
}

void DSAVisualizerPage::drawLabel(
    qreal x,
    qreal y,
    const QString &text
    )
{
    QFont font("Segoe UI", 11);
    font.setBold(true);

    auto *item = scene->addSimpleText(
        text, font
        );

    item->setBrush(textColor());
    item->setPos(x, y);
}

void DSAVisualizerPage::drawEmpty(
    const QString &message
    )
{
    drawLabel(30, 40, message);
}

void DSAVisualizerPage::drawNode(
    const QPointF &center,
    const QString &title,
    const QString &subtitle,
    const QColor &color
    )
{
    QRectF rect(
        center.x() - NODE_WIDTH / 2,
        center.y() - NODE_HEIGHT / 2,
        NODE_WIDTH,
        NODE_HEIGHT
        );

    QColor fill(
        darkMode ? "#1E293B" : "#FFFFFF"
        );

    auto *box = scene->addRect(
        rect,
        QPen(color, 2),
        QBrush(fill)
        );

    box->setToolTip(
        title + "\n" + subtitle
        );

    QFont titleFont("Segoe UI", 10);
    titleFont.setBold(true);

    QFont subtitleFont("Segoe UI", 9);

    QString shortTitle =
        QFontMetrics(titleFont).elidedText(
            title, Qt::ElideRight, 134
            );

    QString shortSubtitle =
        QFontMetrics(subtitleFont).elidedText(
            subtitle, Qt::ElideRight, 134
            );

    auto *titleItem = scene->addSimpleText(
        shortTitle,
        titleFont
        );

    titleItem->setBrush(textColor());

    titleItem->setPos(
        center.x() -
            titleItem->boundingRect().width() / 2,
        rect.top() + 10
        );

    auto *subtitleItem = scene->addSimpleText(
        shortSubtitle,
        subtitleFont
        );

    subtitleItem->setBrush(textColor());

    subtitleItem->setPos(
        center.x() -
            subtitleItem->boundingRect().width() / 2,
        rect.top() + 35
        );
}

void DSAVisualizerPage::drawArrow(
    const QPointF &from,
    const QPointF &to
    )
{
    QColor color("#64748B");

    QLineF line(from, to);

    if (line.length() < 1)
        return;

    scene->addLine(
        line,
        QPen(color, 1.8)
        );

    QPointF direction =
        (to - from) / line.length();

    QPointF perpendicular(
        -direction.y(),
        direction.x()
        );

    QPointF left =
        to - direction * 9 + perpendicular * 5;

    QPointF right =
        to - direction * 9 - perpendicular * 5;

    QPolygonF arrowHead;

    arrowHead << to << left << right;

    scene->addPolygon(
        arrowHead,
        QPen(Qt::NoPen),
        QBrush(color)
        );
}

void DSAVisualizerPage::drawRow(
    const QStringList &titles,
    const QStringList &subtitles,
    qreal y,
    const QColor &color
    )
{
    for (int i = 0; i < titles.size(); ++i)
    {
        QPointF center(
            100 + i * NODE_SPACING,
            y
            );

        if (i > 0)
        {
            drawArrow(
                QPointF(
                    center.x() - NODE_SPACING
                        + NODE_WIDTH / 2,
                    y
                    ),
                QPointF(
                    center.x() - NODE_WIDTH / 2,
                    y
                    )
                );
        }

        drawNode(
            center,
            titles[i],
            subtitles.value(i),
            color
            );
    }
}

// MAX HEAP

void DSAVisualizerPage::drawHeap()
{
    auto patients = patientManager->getHeapData();

    descriptionLabel->setText(
        QString(
            "Max Heap | %1 emergency patients | "
            "The highest-priority patient is at the root."
            ).arg(static_cast<int>(patients.size()))
        );

    if (patients.empty())
    {
        drawEmpty("Emergency heap is empty.");
        return;
    }

    std::vector<QPointF> positions(
        patients.size()
        );

    int position = 0;

    std::function<void(size_t, int)> layoutTree;

    layoutTree = [&](size_t index, int depth)
    {
        if (index >= patients.size())
            return;

        layoutTree(
            2 * index + 1,
            depth + 1
            );

        positions[index] = QPointF(
            100 + position * NODE_SPACING,
            90 + depth * 110
            );

        ++position;

        layoutTree(
            2 * index + 2,
            depth + 1
            );
    };

    layoutTree(0, 0);

    drawLabel(25, 15, "Emergency Priority Tree");

    for (size_t i = 1; i < patients.size(); ++i)
    {
        size_t parent = (i - 1) / 2;

        drawArrow(
            positions[parent] + QPointF(0, 32),
            positions[i] - QPointF(0, 32)
            );
    }

    for (size_t i = 0; i < patients.size(); ++i)
    {
        const Patient &patient = patients[i];

        QString title =
            QString("#%1 %2").arg(patient.id).arg(
                QString::fromStdString(patient.name)
                );

        drawNode(
            positions[i],
            title,
            QString("Priority %1").arg(
                patient.priority
                ),
            priorityColor(patient.priority)
            );
    }
}

// LINKED LIST

void DSAVisualizerPage::drawLinkedList()
{
    auto patients =
        patientManager->getAllPatients();

    descriptionLabel->setText(
        QString(
            "Singly Linked List | %1 records | "
            "Each node links to the next patient."
            ).arg(static_cast<int>(patients.size()))
        );

    if (patients.empty())
    {
        drawEmpty("Linked list is empty.");
        return;
    }

    QStringList titles;
    QStringList subtitles;

    for (const Patient &patient : patients)
    {
        titles.append(
            QString("#%1 %2").arg(patient.id).arg(
                QString::fromStdString(patient.name)
                )
            );

        subtitles.append(
            QString::fromStdString(patient.status)
            );
    }

    titles.append("NULL");
    subtitles.append("End of list");

    drawLabel(25, 20, "HEAD");

    drawRow(
        titles,
        subtitles,
        100,
        QColor("#2563EB")
        );
}

// QUEUE

void DSAVisualizerPage::drawQueue()
{
    auto ids = patientManager->getQueueData();

    descriptionLabel->setText(
        QString(
            "FIFO Queue | %1 waiting patients | "
            "First In, First Out."
            ).arg(static_cast<int>(ids.size()))
        );

    if (ids.empty())
    {
        drawEmpty("Normal waiting queue is empty.");
        return;
    }

    QStringList titles;
    QStringList subtitles;

    for (int id : ids)
    {
        const Patient *patient =
            patientManager->searchPatient(id);

        titles.append(
            QString("Patient #%1").arg(id)
            );

        subtitles.append(
            patient
                ? QString::fromStdString(patient->name)
                : QString("Waiting")
            );
    }

    drawLabel(25, 20, "FRONT");
    drawRow(
        titles,
        subtitles,
        100,
        QColor("#10B981")
        );

    drawLabel(
        25 + (ids.size() - 1) * NODE_SPACING,
        150,
        "REAR"
        );
}

// STACK

void DSAVisualizerPage::drawStack()
{
    auto actions = patientManager->getStackData();

    descriptionLabel->setText(
        QString(
            "Undo Stack | %1 actions | "
            "Last In, First Out."
            ).arg(static_cast<int>(actions.size()))
        );

    if (actions.empty())
    {
        drawEmpty("Undo stack is empty.");
        return;
    }

    drawLabel(25, 15, "TOP");

    for (size_t i = 0; i < actions.size(); ++i)
    {
        qreal y = 90 + i * 100;

        if (i > 0)
        {
            drawArrow(
                QPointF(100, y - 100 + 32),
                QPointF(100, y - 32)
                );
        }

        drawNode(
            QPointF(100, y),
            QString::fromStdString(
                actions[i].description
                ),
            i == 0
                ? QString("Next undo")
                : QString("Previous action"),
            QColor("#8B5CF6")
            );
    }

    drawLabel(
        25,
        90 + actions.size() * 100 - 50,
        "BOTTOM"
        );
}

// HASH TABLE

void DSAVisualizerPage::drawHashTable()
{
    auto buckets =
        patientManager->getHashTableData();

    descriptionLabel->setText(
        QString(
            "Hash Table | Capacity: %1 | "
            "Load factor: %2 | Separate chaining."
            ).arg(
                patientManager->getHashCapacity()
                ).arg(
                patientManager->getHashLoadFactor(),
                0, 'f', 2
                )
        );

    drawLabel(25, 15, "Hash Buckets");

    for (size_t i = 0; i < buckets.size(); ++i)
    {
        qreal y = 90 + i * 94;

        drawNode(
            QPointF(100, y),
            QString("Bucket %1").arg(
                static_cast<int>(i)
                ),
            QString("%1 records").arg(
                static_cast<int>(buckets[i].size())
                ),
            QColor("#64748B")
            );

        for (size_t j = 0;
             j < buckets[i].size();
             ++j)
        {
            int id = buckets[i][j];

            qreal x =
                100 + (j + 1) * NODE_SPACING;

            drawArrow(
                QPointF(
                    x - NODE_SPACING + 75,
                    y
                    ),
                QPointF(x - 75, y)
                );

            const Patient *patient =
                patientManager->searchPatient(id);

            drawNode(
                QPointF(x, y),
                QString("#%1").arg(id),
                patient
                    ? QString::fromStdString(
                          patient->name
                          )
                    : QString(),
                QColor("#06B6D4")
                );
        }
    }
}

// BINARY SEARCH TREE

void DSAVisualizerPage::drawBST()
{
    auto inorder =
        patientManager->getBSTInorder();

    auto preorder =
        patientManager->getBSTPreorder();

    auto postorder =
        patientManager->getBSTPostorder();

    descriptionLabel->setText(
        QString(
            "Binary Search Tree | %1 nodes | "
            "Height: %2 | Ordered by patient ID."
            ).arg(
                static_cast<int>(inorder.size())
                ).arg(
                patientManager->getBSTHeight()
                )
        );

    if (inorder.empty())
    {
        drawEmpty("Binary search tree is empty.");
        return;
    }

    auto formatTraversal =
        [](const std::vector<int> &values)
    {
        QStringList result;

        for (int id : values)
            result.append(QString::number(id));

        return result.join("   ");
    };

    drawLabel(
        25, 10,
        "Inorder: " + formatTraversal(inorder)
        );

    drawLabel(
        25, 36,
        "Preorder: " + formatTraversal(preorder)
        );

    drawLabel(
        25, 62,
        "Postorder: " + formatTraversal(postorder)
        );

    QHash<int, int> inorderPositions;

    for (int i = 0;
         i < static_cast<int>(inorder.size());
         ++i)
    {
        inorderPositions.insert(inorder[i], i);
    }

    size_t cursor = 0;

    std::function<void(
        int, int, int, QPointF, bool
        )> buildTree;

    buildTree = [&](int left,
                    int right,
                    int depth,
                    QPointF parent,
                    bool hasParent)
    {
        if (left > right ||
            cursor >= preorder.size())
        {
            return;
        }

        int id = preorder[cursor++];

        int middle =
            inorderPositions.value(id, -1);

        if (middle < left || middle > right)
            return;

        QPointF center(
            100 + middle * NODE_SPACING,
            150 + depth * 108
            );

        if (hasParent)
        {
            drawArrow(
                parent + QPointF(0, 32),
                center - QPointF(0, 32)
                );
        }

        const Patient *patient =
            patientManager->searchPatient(id);

        drawNode(
            center,
            QString("ID %1").arg(id),
            patient
                ? QString::fromStdString(patient->name)
                : QString(),
            QColor("#6366F1")
            );

        buildTree(
            left,
            middle - 1,
            depth + 1,
            center,
            true
            );

        buildTree(
            middle + 1,
            right,
            depth + 1,
            center,
            true
            );
    };

    buildTree(
        0,
        static_cast<int>(inorder.size()) - 1,
        0,
        QPointF(),
        false
        );
}

// MERGE SORT

void DSAVisualizerPage::drawMergeSort()
{
    auto original =
        patientManager->getAllPatients();

    auto sorted =
        patientManager->getSortedPatients(
            SortField::Priority,
            false
            );

    descriptionLabel->setText(
        "Merge Sort | O(n log n) time complexity | "
        "Original records versus descending priority."
        );

    if (original.empty())
    {
        drawEmpty("No records available to sort.");
        return;
    }

    QStringList originalTitles;
    QStringList originalSubtitles;

    QStringList sortedTitles;
    QStringList sortedSubtitles;

    for (const Patient &patient : original)
    {
        originalTitles.append(
            QString("#%1 %2").arg(patient.id).arg(
                QString::fromStdString(patient.name)
                )
            );

        originalSubtitles.append(
            QString("Priority %1").arg(
                patient.priority
                )
            );
    }

    for (const Patient &patient : sorted)
    {
        sortedTitles.append(
            QString("#%1 %2").arg(patient.id).arg(
                QString::fromStdString(patient.name)
                )
            );

        sortedSubtitles.append(
            QString("Priority %1").arg(
                patient.priority
                )
            );
    }

    drawLabel(25, 20, "Original Patient Order");

    drawRow(
        originalTitles,
        originalSubtitles,
        95,
        QColor("#64748B")
        );

    drawLabel(
        25, 170,
        "After Merge Sort - Highest Priority First"
        );

    drawRow(
        sortedTitles,
        sortedSubtitles,
        245,
        QColor("#10B981")
        );
}