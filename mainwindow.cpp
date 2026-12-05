#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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

