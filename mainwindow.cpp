#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QInputDialog>
#include <QMessageBox>
#include <QTimer>
#include <QSpinBox>
#include "progress_tracker.h"
#include <QtWidgets>
#include "data.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tabWidget->setCurrentIndex(0);
    ui->dateEdit->setDate(QDate::currentDate());
    ui->taskList->hide();

    loadData("subjects.txt", "tasks.txt");

    for (int i = 0; i < subjectCount; i++) {
        ui->listWidget->addItem(QString::fromStdString(subjects[i].name));
        ui->subjectBox->addItem(QString::fromStdString(subjects[i].name));
    }
    for (int i = 0; i < taskCount; i++) {
        int row = ui->taskTable->rowCount();
        ui->taskTable->insertRow(row);
        ui->taskTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(tasks[i].subject)));
        ui->taskTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(tasks[i].topic)));
        QDate d = QDate::fromString(QString::fromStdString(tasks[i].deadline), "yyyy-MM-dd");
        ui->taskTable->setItem(row, 2, new QTableWidgetItem(d.toString("dd-MM-yyyy")));
        ui->taskTable->setItem(row, 3, new QTableWidgetItem(priorityText(tasks[i].priority).c_str()));
        ui->taskTable->setItem(row, 4, new QTableWidgetItem(tasks[i].done ? "Done" : "Pending"));
        ui->taskTable->setItem(row, 5, new QTableWidgetItem(QString::number(tasks[i].plannedHours)));
    }

    updateProgress();

    connect(ui->doneButton, &QPushButton::clicked, this, &MainWindow::onDoneButtonClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteButtonClicked);

    connect(ui->editButton, &QPushButton::clicked, this, [this]() {
        int row = ui->taskTable->currentRow();
        if (row < 0) {
            QMessageBox::warning(this, "Edit Task", "Please click a task row first.");
            return;
        }
        bool ok;
        QString topic = QInputDialog::getText(this, "Edit Task", "New topic:",
                                              QLineEdit::Normal, ui->taskTable->item(row, 1)->text(), &ok);
        if (!ok || topic == "") return;
        ui->taskTable->item(row, 1)->setText(topic);
        if (row < taskCount) {
            editTask(row,
                     topic.toStdString(),
                     ui->taskTable->item(row, 2)->text().toStdString(),
                     ui->priorityBox->currentIndex() + 1,
                     ui->taskTable->item(row, 5)->text().toFloat());
            saveData("subjects.txt", "tasks.txt");
        }
    });

    ui->statusFilter->addItems({"All", "Pending", "Done"});
    connect(ui->statusFilter, &QComboBox::currentTextChanged, this, [this](const QString &choice) {
        if (choice == "All") {
            for (int i = 0; i < ui->taskTable->rowCount(); i++)
                ui->taskTable->setRowHidden(i, false);
        } else {
            bool completed = (choice == "Done");
            Task tempTasks[MAX_TASKS];
            for (int i = 0; i < ui->taskTable->rowCount(); i++) {
                tempTasks[i].title = ui->taskTable->item(i, 1)->text().toStdString();
                tempTasks[i].completed = (ui->taskTable->item(i, 4)->text() == "Done");
            }
            int result[MAX_TASKS];
            int found = filterTasksByStatus(tempTasks, ui->taskTable->rowCount(), completed, result);
            for (int i = 0; i < ui->taskTable->rowCount(); i++)
                ui->taskTable->setRowHidden(i, true);
            for (int i = 0; i < found; i++)
                ui->taskTable->setRowHidden(result[i], false);
        }
    });

    connect(ui->editSubjectButton, &QPushButton::clicked, this, [this]() {
        int row = ui->listWidget->currentRow();
        if (row < 0) {
            QMessageBox::warning(this, "Edit Subject", "Please click a subject first.");
            return;
        }
        QString oldName = ui->listWidget->item(row)->text();
        bool ok;
        QString newName = QInputDialog::getText(this, "Edit Subject", "New name:",
                                                QLineEdit::Normal, oldName, &ok);
        if (!ok || newName == "") return;
        ui->listWidget->item(row)->setText(newName);
        ui->subjectBox->setItemText(row, newName);
        for (int r = 0; r < ui->taskTable->rowCount(); r++) {
            if (ui->taskTable->item(r, 0)->text() == oldName) {
                ui->taskTable->item(r, 0)->setText(newName);
            }
        }
        editSubject(oldName.toStdString(), newName.toStdString());
        saveData("subjects.txt", "tasks.txt");
        updateProgress();
    });

    connect(ui->deleteSubjectButton, &QPushButton::clicked, this, [this]() {
        int row = ui->listWidget->currentRow();
        if (row < 0) {
            QMessageBox::warning(this, "Delete Subject", "Please click a subject first.");
            return;
        }
        QString name = ui->listWidget->item(row)->text();
        QMessageBox::StandardButton answer = QMessageBox::question(
            this, "Delete Subject", "Delete this subject and all its tasks?");
        if (answer != QMessageBox::Yes) return;
        for (int r = ui->taskTable->rowCount() - 1; r >= 0; r--) {
            if (ui->taskTable->item(r, 0)->text() == name) {
                ui->taskTable->removeRow(r);
            }
        }
        delete ui->listWidget->takeItem(row);
        ui->subjectBox->removeItem(row);
        deleteSubject(name.toStdString());
        saveData("subjects.txt", "tasks.txt");
        updateProgress();
    });

    connect(ui->sortButton, &QPushButton::clicked, this, [this]() {
        Task tempTasks[MAX_TASKS];
        int n = ui->taskTable->rowCount();
        for (int i = 0; i < n; i++) {
            tempTasks[i].title = ui->taskTable->item(i, 1)->text().toStdString();
            QDate d = QDate::fromString(ui->taskTable->item(i, 2)->text(), "dd-MM-yyyy");
            tempTasks[i].deadline = {d.day(), d.month(), d.year()};
            tempTasks[i].completed = (ui->taskTable->item(i, 4)->text() == "Done");
        }
        sortTasksByDeadline(tempTasks, n);
        for (int i = 0; i < n; i++) {
            ui->taskTable->item(i, 1)->setText(QString::fromStdString(tempTasks[i].title));
        }
        colorOverdue();
    });

    connect(ui->searchEdit, &QLineEdit::textChanged, this, [this](const QString &text) {
        Task tempTasks[MAX_TASKS];
        int n = ui->taskTable->rowCount();
        for (int i = 0; i < n; i++) {
            tempTasks[i].title = ui->taskTable->item(i, 1)->text().toStdString();
        }
        int result[MAX_TASKS];
        int found = searchTasksByTitle(tempTasks, n, text.toStdString(), result);
        for (int i = 0; i < n; i++) ui->taskTable->setRowHidden(i, true);
        for (int i = 0; i < found; i++) ui->taskTable->setRowHidden(result[i], false);
    });

    connect(qApp, &QCoreApplication::aboutToQuit, this, [this]() {
        saveData("subjects.txt", "tasks.txt");
    });

    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::onResetButtonClicked);
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartButtonClicked);
    totalSeconds = 25 * 60;
    secondsLeft = totalSeconds;
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::tick);
    connect(ui->minutesBox, &QSpinBox::valueChanged, this, [this](int m) {
        if (timer->isActive()) return;
        totalSeconds = m * 60;
        secondsLeft = totalSeconds;
        ui->timerLabel->setText(QString("%1:00").arg(m, 2, 10, QChar('0')));
    });

    connect(ui->gpaButton, &QPushButton::clicked, this, &MainWindow::onGpaButtonClicked);
    connect(ui->percentButton, &QPushButton::clicked, this, &MainWindow::onPercentButtonClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onPushButton_2Clicked);

    setWindowTitle("StudyMate ♡");
    setStyleSheet(
        "QMainWindow, QWidget { background-color: #EEF4FB; color: #3F4E66; font-size: 14px; }"
        "QPushButton { background-color: #A9C8EE; border: 2px solid #8FB4E3; border-radius: 14px; padding: 8px 12px; font-weight: bold; color: white; }"
        "QPushButton:hover { background-color: #8FB4E3; }"
        "QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit { background: white; border: 2px solid #C9DAF0; border-radius: 12px; padding: 6px; }"
        "QListWidget, QTableWidget { background: white; border: 2px solid #C9DAF0; border-radius: 12px; padding: 6px; }"
        "QListWidget::item { padding: 12px; border-bottom: 1px solid #E3EEF9; font-size: 15px; }"
        "QListWidget::item:selected, QTableWidget::item:selected { background: #CFE0F5; color: #3F4E66; border-radius: 8px; }"
        "QHeaderView::section { background: #DCE8F7; color: #3F4E66; border: none; padding: 6px; font-weight: bold; }"
        "QTabBar::tab { background: #DCE8F7; border-radius: 10px; padding: 8px 16px; margin: 2px; }"
        "QTabBar::tab:selected { background: #A9C8EE; color: white; font-weight: bold; }"
        "QProgressBar { background: #DCE8F7; border: none; border-radius: 8px; text-align: center; }"
        "QProgressBar::chunk { background: #8FB4E3; border-radius: 8px; }"
        );

    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPushButtonClicked);

    setStyleSheet(styleSheet() +
                  "QFrame#card { background: white; border: 2px solid #D5E3F5; border-radius: 18px; }"
                  "QFrame#card QLabel { background: transparent; }"
                  "QLabel#cardTitle { font-size: 16px; font-weight: bold; color: #5C86BE; }"
                  "QLabel#pageTitle { font-size: 22px; font-weight: bold; color: #3F4E66; }"
                  "QFrame#card QListWidget, QFrame#card QTableWidget { border: none; }"
                  );

    auto makeCard = [](const QString &title, QVBoxLayout *&inner) -> QFrame * {
        QFrame *card = new QFrame;
        card->setObjectName("card");
        inner = new QVBoxLayout(card);
        inner->setContentsMargins(16, 12, 16, 16);
        inner->setSpacing(10);
        QLabel *t = new QLabel(title);
        t->setObjectName("cardTitle");
        inner->addWidget(t);
        return card;
    };

    // ---------- DASHBOARD ----------
    {
        delete ui->tab->layout();
        QVBoxLayout *page = new QVBoxLayout(ui->tab);
        page->setContentsMargins(16, 16, 16, 16);
        page->setSpacing(14);

        QLabel *hello = new QLabel("StudyMate ♡   your study planner");
        hello->setObjectName("pageTitle");
        page->addWidget(hello);

        QVBoxLayout *c1;
        QFrame *summary = makeCard("Summary", c1);
        ui->summaryLabel->setStyleSheet("font-size: 18px; font-weight: bold;");
        c1->addWidget(ui->summaryLabel);
        page->addWidget(summary);

        QHBoxLayout *row = new QHBoxLayout;
        row->setSpacing(14);

        QVBoxLayout *c2;
        QFrame *pomo = makeCard("Pomodoro timer", c2);

        QHBoxLayout *pomoRow = new QHBoxLayout;
        QVBoxLayout *timerCol = new QVBoxLayout;

        ui->timerLabel->setAlignment(Qt::AlignCenter);
        ui->timerLabel->setStyleSheet("font-size: 56px; font-weight: bold; color: #6F9AD3;");
        timerCol->addWidget(ui->timerLabel);
        timerCol->addWidget(new QLabel("Study minutes:"));
        ui->minutesBox->setSuffix(" min");
        ui->minutesBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        timerCol->addWidget(ui->minutesBox);

        QHBoxLayout *pb = new QHBoxLayout;
        pb->addWidget(ui->startButton);
        pb->addWidget(ui->resetButton);
        timerCol->addLayout(pb);

        QLabel *cinnamoroll = new QLabel;
        cinnamoroll->setPixmap(QPixmap("cinnamoroll.png").scaled(140, 140, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        cinnamoroll->setAlignment(Qt::AlignCenter);
        cinnamoroll->setStyleSheet("background: transparent;");

        pomoRow->addLayout(timerCol, 3);
        pomoRow->addWidget(cinnamoroll, 1);
        c2->addLayout(pomoRow);

        row->addWidget(pomo, 3);

        QVBoxLayout *c3;
        QFrame *calc = makeCard("Calculators", c3);
        c3->addWidget(ui->gpaButton);
        c3->addWidget(ui->percentButton);
        c3->addStretch();
        row->addWidget(calc, 2);

        page->addLayout(row);

        QVBoxLayout *c4;
        QFrame *quoteCard = makeCard("daily reminder", c4);
        QLabel *quote = new QLabel("“small steps every day add up to big results.” ♡");
        quote->setStyleSheet("font-size: 15px; color: #5C86BE; font-style: italic;");
        c4->addWidget(quote);
        page->addWidget(quoteCard);

        page->addStretch();
    }

    // ---------- SUBJECTS ----------
    {
        delete ui->tab_2->layout();
        QVBoxLayout *page = new QVBoxLayout(ui->tab_2);
        page->setContentsMargins(16, 16, 16, 16);
        page->setSpacing(14);

        QVBoxLayout *c1;
        QFrame *addCard = makeCard("Add a subject", c1);
        ui->lineEdit->setPlaceholderText("Subject name, e.g. PF");
        ui->pushButton->setText("Add subject");
        ui->editSubjectButton->setText("Edit");
        ui->deleteSubjectButton->setText("Delete");
        QHBoxLayout *r = new QHBoxLayout;
        r->addWidget(ui->lineEdit, 1);
        r->addWidget(ui->pushButton);
        r->addWidget(ui->editSubjectButton);
        r->addWidget(ui->deleteSubjectButton);
        c1->addLayout(r);
        page->addWidget(addCard);

        QVBoxLayout *c2;
        QFrame *listCard = makeCard("My subjects", c2);
        c2->addWidget(ui->listWidget);
        page->addWidget(listCard, 1);
    }

    // ---------- TASKS ----------
    {
        delete ui->tab_3->layout();
        QVBoxLayout *page = new QVBoxLayout(ui->tab_3);
        page->setContentsMargins(16, 16, 16, 16);
        page->setSpacing(14);

        QVBoxLayout *c1;
        QFrame *addCard = makeCard("Add a task", c1);
        ui->taskEdit->setPlaceholderText("e.g. Loops chapter");
        ui->dateEdit->setCalendarPopup(true);
        ui->hoursBox->setSuffix(" h");
        ui->hoursBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
        ui->pushButton_2->setText("Add task");
        QGridLayout *g = new QGridLayout;
        g->setHorizontalSpacing(10);
        g->addWidget(new QLabel("Subject"), 0, 0);
        g->addWidget(ui->subjectBox, 1, 0);
        g->addWidget(new QLabel("Topic"), 0, 1);
        g->addWidget(ui->taskEdit, 1, 1);
        g->addWidget(new QLabel("Deadline"), 0, 2);
        g->addWidget(ui->dateEdit, 1, 2);
        g->addWidget(new QLabel("Priority"), 0, 3);
        g->addWidget(ui->priorityBox, 1, 3);
        g->addWidget(new QLabel("Hours"), 0, 4);
        g->addWidget(ui->hoursBox, 1, 4);
        g->addWidget(ui->pushButton_2, 1, 5);
        g->setColumnStretch(1, 2);
        c1->addLayout(g);
        page->addWidget(addCard);

        QVBoxLayout *c2;
        QFrame *tableCard = makeCard("My tasks", c2);
        ui->searchEdit->setPlaceholderText("Search tasks...");
        ui->sortButton->setText("Sort by date");
        QHBoxLayout *tools = new QHBoxLayout;
        tools->addWidget(ui->searchEdit, 1);
        tools->addWidget(new QLabel("Show:"));
        tools->addWidget(ui->statusFilter);
        tools->addWidget(ui->sortButton);
        c2->addLayout(tools);

        ui->taskTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->taskTable->verticalHeader()->setVisible(false);
        ui->taskTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->taskTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        c2->addWidget(ui->taskTable, 1);

        ui->doneButton->setText("Mark done");
        ui->editButton->setText("Edit");
        ui->deleteButton->setText("Delete");
        QHBoxLayout *acts = new QHBoxLayout;
        acts->addWidget(ui->doneButton);
        acts->addWidget(ui->editButton);
        acts->addWidget(ui->deleteButton);
        c2->addLayout(acts);
        page->addWidget(tableCard, 1);
    }

    // ---------- PROGRESS ----------
    {
        delete ui->tab_4->layout();
        QVBoxLayout *page = new QVBoxLayout(ui->tab_4);
        page->setContentsMargins(16, 16, 16, 16);
        page->setSpacing(14);

        QVBoxLayout *c1;
        QFrame *overall = makeCard("Overall progress", c1);
        ui->progressBar->setMinimumHeight(26);
        c1->addWidget(ui->progressBar);
        page->addWidget(overall);

        QVBoxLayout *c2;
        QFrame *bySubject = makeCard("Progress by subject", c2);
        c2->addWidget(ui->subjectProgressList);
        page->addWidget(bySubject, 1);

        QLabel *miffy = new QLabel;
        miffy->setPixmap(QPixmap("miffy.png").scaled(90, 90, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        miffy->setAlignment(Qt::AlignCenter);
        miffy->setStyleSheet("background: transparent;");
        page->addWidget(miffy);
    }

    resize(1050, 720);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onPushButtonClicked()
{
    QString name = ui->lineEdit->text();
    if (name == "") {
        QMessageBox::warning(this, "Add Subject", "Please type a subject name.");
        return;
    }
    addSubject(name.toStdString());
    ui->listWidget->addItem(name);
    ui->subjectBox->addItem(name);
    ui->lineEdit->clear();
    saveData("subjects.txt", "tasks.txt");
}

void MainWindow::onPushButton_2Clicked()
{
    QString topic = ui->taskEdit->text();
    if (topic == "") {
        QMessageBox::warning(this, "Add Task", "Please type a topic.");
        return;
    }
    QString subject = ui->subjectBox->currentText();
    if (subject == "") {
        QMessageBox::warning(this, "Add Task", "Please add a subject first.");
        return;
    }

    int prio = ui->priorityBox->currentIndex() + 1;
    addTask(subject.toStdString(),
            topic.toStdString(),
            ui->dateEdit->date().toString("yyyy-MM-dd").toStdString(),
            prio,
            ui->hoursBox->value());

    QString line = subject + " | " + topic + " | " +
                   ui->dateEdit->date().toString("dd-MM-yyyy") + " | " +
                   ui->priorityBox->currentText();
    int row = ui->taskTable->rowCount();
    ui->taskTable->insertRow(row);
    ui->taskTable->setItem(row, 0, new QTableWidgetItem(subject));
    ui->taskTable->setItem(row, 1, new QTableWidgetItem(topic));
    ui->taskTable->setItem(row, 2, new QTableWidgetItem(ui->dateEdit->date().toString("dd-MM-yyyy")));
    ui->taskTable->setItem(row, 3, new QTableWidgetItem(ui->priorityBox->currentText()));
    ui->taskTable->setItem(row, 4, new QTableWidgetItem("Pending"));
    ui->taskTable->setItem(row, 5, new QTableWidgetItem(QString::number(ui->hoursBox->value())));

    ui->taskList->addItem(line);
    ui->taskEdit->clear();
    updateProgress();
    saveData("subjects.txt", "tasks.txt");
}

void MainWindow::onPercentButtonClicked()
{
    bool ok1, ok2;
    double got = QInputDialog::getDouble(this, "Percentage", "Marks you got:", 0, 0, 100000, 2, &ok1);
    if (!ok1) return;
    double total = QInputDialog::getDouble(this, "Percentage", "Total marks:", 100, 1, 100000, 2, &ok2);
    if (!ok2) return;
    double percent = got / total * 100;
    QMessageBox::information(this, "Result", QString::number(percent, 'f', 2) + " %");
}

void MainWindow::onGpaButtonClicked()
{
    bool ok;
    int n = QInputDialog::getInt(this, "GPA", "How many courses?", 5, 1, 12, 1, &ok);
    if (!ok) return;
    double totalPoints = 0;
    double totalCredits = 0;
    for (int i = 1; i <= n; i++) {
        double gp = QInputDialog::getDouble(this, "GPA", "Course " + QString::number(i) + " grade points (0-4):", 0, 0, 4, 2, &ok);
        if (!ok) return;
        double ch = QInputDialog::getDouble(this, "GPA", "Course " + QString::number(i) + " credit hours:", 3, 0.5, 6, 1, &ok);
        if (!ok) return;
        totalPoints += gp * ch;
        totalCredits += ch;
    }
    double gpa = totalPoints / totalCredits;
    QMessageBox::information(this, "Your GPA", QString::number(gpa, 'f', 2));
}

void MainWindow::tick()
{
    secondsLeft--;
    int m = secondsLeft / 60;
    int s = secondsLeft % 60;
    ui->timerLabel->setText(QString("%1:%2").arg(m, 2, 10, QChar('0')).arg(s, 2, 10, QChar('0')));
    if (secondsLeft <= 0) {
        timer->stop();
        ui->startButton->setText("Start");
        secondsLeft = totalSeconds;
        ui->timerLabel->setText(QString("%1:00").arg(totalSeconds / 60, 2, 10, QChar('0')));
        QMessageBox::information(this, "Pomodoro", "Time's up! Take a break.");
    }
}

void MainWindow::onStartButtonClicked()
{
    if (timer->isActive()) {
        timer->stop();
        ui->startButton->setText("Start");
    } else {
        timer->start(1000);
        ui->startButton->setText("Pause");
    }
}

void MainWindow::onResetButtonClicked()
{
    timer->stop();
    secondsLeft = totalSeconds;
    ui->timerLabel->setText(QString("%1:00").arg(totalSeconds / 60, 2, 10, QChar('0')));
    ui->startButton->setText("Start");
}

void MainWindow::onDoneButtonClicked()
{
    int row = ui->taskTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Mark Done", "Please click a task row first.");
        return;
    }
    ui->taskTable->item(row, 4)->setText("Done");
    if (row < taskCount) {
        markTaskDone(row, true);
        saveData("subjects.txt", "tasks.txt");
    }
    updateProgress();
}

void MainWindow::updateProgress()
{
    int total = ui->taskTable->rowCount();
    int done = 0;
    for (int i = 0; i < total; i++) {
        if (ui->taskTable->item(i, 4)->text() == "Done") done++;
    }

    Task tempTasks[MAX_TASKS];
    for (int i = 0; i < total; i++) {
        tempTasks[i].id = i;
        tempTasks[i].subjectId = i;
        tempTasks[i].title = ui->taskTable->item(i, 1)->text().toStdString();
        QDate d = QDate::fromString(ui->taskTable->item(i, 2)->text(), "dd-MM-yyyy");
        tempTasks[i].deadline = {d.day(), d.month(), d.year()};
        tempTasks[i].hours = ui->taskTable->item(i, 5)->text().toFloat();
        tempTasks[i].completed = (ui->taskTable->item(i, 4)->text() == "Done");
    }

    int overallPct = (total > 0) ? (int)overallProgress(tempTasks, total) : 0;
    ui->progressBar->setValue(overallPct);

    colorOverdue();
    ui->summaryLabel->setText(QString("Tasks: %1   Done: %2   Pending: %3").arg(total).arg(done).arg(total - done));

    ui->subjectProgressList->clear();
    for (int s = 0; s < ui->listWidget->count(); s++) {
        QString name = ui->listWidget->item(s)->text();
        int t = 0, dCount = 0;
        for (int r = 0; r < ui->taskTable->rowCount(); r++) {
            if (ui->taskTable->item(r, 0)->text() == name) {
                t++;
                if (ui->taskTable->item(r, 4)->text() == "Done") dCount++;
            }
        }
        double pct = (t > 0) ? subjectProgress(tempTasks, total, s) : 0.0;
        ui->subjectProgressList->addItem(name + " - " + QString::number((int)pct) + "%  (" + QString::number(dCount) + "/" + QString::number(t) + ")");
    }
}

void MainWindow::onDeleteButtonClicked()
{
    int row = ui->taskTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Delete Task", "Please click a task row first.");
        return;
    }
    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete Task", "Are you sure you want to delete this task?");
    if (answer == QMessageBox::Yes) {
        ui->taskTable->removeRow(row);
        if (row < taskCount) {
            deleteTask(row);
            saveData("subjects.txt", "tasks.txt");
        }
        updateProgress();
    }
}

void MainWindow::colorOverdue()
{
    Date today = getToday();
    for (int i = 0; i < ui->taskTable->rowCount(); i++) {
        QDate d = QDate::fromString(ui->taskTable->item(i, 2)->text(), "dd-MM-yyyy");
        Date deadline = {d.day(), d.month(), d.year()};
        bool done = ui->taskTable->item(i, 4)->text() == "Done";
        bool late = !done && compareDates(deadline, today) < 0;
        for (int c = 0; c < 5; c++) {
            if (late) {
                ui->taskTable->item(i, c)->setBackground(QColor("#FFB3B3"));
            } else {
                ui->taskTable->item(i, c)->setBackground(QBrush());
            }
        }
    }
}