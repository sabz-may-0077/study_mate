#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QInputDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->gpaButton, &QPushButton::clicked, this, &MainWindow::onGpaButtonClicked);
    connect(ui->percentButton, &QPushButton::clicked, this, &MainWindow::onPercentButtonClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onPushButton_2Clicked);
    setWindowTitle("StudyMate ♡");
    setStyleSheet(
        "QMainWindow, QWidget { background-color: #FFF0F6; color: #5A4A6A; font-size: 14px; }"
        "QPushButton { background-color: #FFB6D9; border: 2px solid #FF8FC4; border-radius: 14px; padding: 8px 16px; font-weight: bold; color: white; }"
        "QPushButton:hover { background-color: #FF8FC4; }"
        "QLineEdit { background: white; border: 2px solid #D9C2FF; border-radius: 12px; padding: 6px; }"
        "QListWidget { background: white; border: 2px solid #D9C2FF; border-radius: 12px; padding: 6px; }"
        "QListWidget::item:selected { background: #FFD6EA; color: #5A4A6A; }"
        );
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPushButtonClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onPushButtonClicked()
{
    QString name = ui->lineEdit->text();
    if (name == "") {
        return;
    }
    ui->listWidget->addItem(name);
    ui->lineEdit->clear();
}


void MainWindow::onPushButton_2Clicked()
{
    QString topic = ui->taskEdit->text();
    if (topic == "") {
        return;
    }
    QListWidgetItem *subjectItem = ui->listWidget->currentItem();
    if (subjectItem == nullptr) {
        return;
    }
    QString line = subjectItem->text() + " | " + topic + " | "
                   + ui->dateEdit->date().toString("dd-MM-yyyy") + " | "
                   + ui->priorityBox->currentText();
    ui->taskList->addItem(line);
    ui->taskEdit->clear();
}


void MainWindow::onPercentButtonClicked()
{
    bool ok1, ok2;
    double got = QInputDialog::getDouble(this, "Percentage", "Marks you got:", 0, 0, 100000, 2, &ok1);
    if (!ok1) {
        return;
    }
    double total = QInputDialog::getDouble(this, "Percentage", "Total marks:", 100, 1, 100000, 2, &ok2);
    if (!ok2) {
        return;
    }
    double percent = got / total * 100;
    QMessageBox::information(this, "Result", QString::number(percent, 'f', 2) + " %");
}


void MainWindow::onGpaButtonClicked()
{
    bool ok;
    int n = QInputDialog::getInt(this, "GPA", "How many courses?", 5, 1, 12, 1, &ok);
    if (!ok) {
        return;
    }
    double totalPoints = 0;
    double totalCredits = 0;
    for (int i = 1; i <= n; i++) {
        double gp = QInputDialog::getDouble(this, "GPA", "Course " + QString::number(i) + " grade points (0-4):", 0, 0, 4, 2, &ok);
        if (!ok) {
            return;
        }
        double ch = QInputDialog::getDouble(this, "GPA", "Course " + QString::number(i) + " credit hours:", 3, 0.5, 6, 1, &ok);
        if (!ok) {
            return;
        }
        totalPoints += gp * ch;
        totalCredits += ch;
    }
    double gpa = totalPoints / totalCredits;
    QMessageBox::information(this, "Your GPA", QString::number(gpa, 'f', 2));
}

