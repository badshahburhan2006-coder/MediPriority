#include "activitylogpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>

ActivityLogPage::ActivityLogPage(
    PatientManager *manager,
    QWidget *parent
    )
    : QWidget(parent),
    patientManager(manager)
{
    setupUI();
    refreshData();
}

void ActivityLogPage::setupUI()
{
    setObjectName("pageContainer");

    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    QLabel *heading = new QLabel(
        "System Activity History"
        );

    heading->setObjectName("sectionTitle");

    layout->addWidget(heading);

    QLabel *subtitle = new QLabel(
        "Track patient registration, updates, "
        "deletions, treatment and undo operations."
        );

    subtitle->setObjectName("secondaryText");
    subtitle->setWordWrap(true);

    layout->addWidget(subtitle);

    QHBoxLayout *controls = new QHBoxLayout;

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText(
        "Search activity history..."
        );

    searchEdit->setClearButtonEnabled(true);
    searchEdit->setMinimumHeight(40);

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    controls->addWidget(searchEdit, 1);
    controls->addWidget(refreshButton);

    layout->addLayout(controls);

    countLabel = new QLabel;
    countLabel->setObjectName("secondaryText");

    layout->addWidget(countLabel);

    table = new QTableWidget;

    table->setColumnCount(3);

    table->setHorizontalHeaderLabels(
        {"Sequence", "Action", "Description"}
        );

    table->verticalHeader()->setVisible(false);

    table->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    table->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    table->setAlternatingRowColors(true);
    table->setWordWrap(false);

    table->verticalHeader()->setDefaultSectionSize(42);

    table->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents
        );

    table->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::ResizeToContents
        );

    table->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::Stretch
        );

    layout->addWidget(table, 1);

    QLabel *footer = new QLabel(
        "Latest activity is displayed first."
        );

    footer->setObjectName("secondaryText");

    layout->addWidget(footer);

    connect(
        searchEdit,
        &QLineEdit::textChanged,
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
        &ActivityLogPage::refreshData
        );
}

QString ActivityLogPage::actionType(
    const QString &entry
    ) const
{
    if (entry.startsWith(
            "Registered", Qt::CaseInsensitive))
        return "Registration";

    if (entry.startsWith(
            "Deleted", Qt::CaseInsensitive))
        return "Deletion";

    if (entry.startsWith(
            "Updated", Qt::CaseInsensitive))
        return "Update";

    if (entry.startsWith(
            "Called", Qt::CaseInsensitive))
        return "Treatment";

    if (entry.startsWith(
            "Completed", Qt::CaseInsensitive))
        return "Completed";

    if (entry.startsWith(
            "Undo", Qt::CaseInsensitive))
        return "Undo";

    return "System";
}

void ActivityLogPage::refreshData()
{
    auto log = patientManager->getActivityLog();

    QString query = searchEdit->text().trimmed();

    table->setUpdatesEnabled(false);
    table->setRowCount(0);

    for (int i = static_cast<int>(log.size()) - 1;
         i >= 0;
         --i)
    {
        QString entry =
            QString::fromStdString(log[i]);

        QString type = actionType(entry);

        if (!query.isEmpty() &&
            !entry.contains(
                query, Qt::CaseInsensitive
                ) &&
            !type.contains(
                query, Qt::CaseInsensitive
                ))
        {
            continue;
        }

        int row = table->rowCount();

        table->insertRow(row);

        QTableWidgetItem *sequence =
            new QTableWidgetItem(
                QString::number(i + 1)
                );

        sequence->setTextAlignment(
            Qt::AlignCenter
            );

        QTableWidgetItem *action =
            new QTableWidgetItem(type);

        QTableWidgetItem *description =
            new QTableWidgetItem(entry);

        description->setToolTip(entry);

        table->setItem(row, 0, sequence);
        table->setItem(row, 1, action);
        table->setItem(row, 2, description);
    }

    table->setUpdatesEnabled(true);

    countLabel->setText(
        QString("Showing %1 of %2 activities")
            .arg(table->rowCount())
            .arg(static_cast<int>(log.size()))
        );
}