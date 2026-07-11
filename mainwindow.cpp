#include "mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Локальна система тестування");

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    menuScreen = new MenuScreen(this);
    testScreen = new TestScreen(this);
    resultScreen = new ResultScreen(this);

    stackedWidget->addWidget(menuScreen);
    stackedWidget->addWidget(testScreen);
    stackedWidget->addWidget(resultScreen);

    connect(menuScreen, &MenuScreen::startTestRequested, this, &MainWindow::handleStartTest);
    connect(testScreen, &TestScreen::testFinished, this, &MainWindow::handleTestFinished);
    connect(resultScreen, &ResultScreen::restartRequested, this, &MainWindow::goToMenuScreen);
    connect(resultScreen, &ResultScreen::retryRequested, this, &MainWindow::handleRetryTest);

    setFixedSize(850, 500);
}

MainWindow::~MainWindow() {}

void MainWindow::goToMenuScreen() {
    menuScreen->loadHistory();
    stackedWidget->setCurrentIndex(0);
}

void MainWindow::handleStartTest(const QString &studentName, const QString &filePath, const QString &testName) {
    currentStudentName = studentName;
    currentTestName = testName;
    currentFilePath = filePath;

    if (testScreen->loadTestFromJson(filePath)) {
        stackedWidget->setCurrentIndex(1);
    }
}

void MainWindow::handleRetryTest() {
    if (testScreen->loadTestFromJson(currentFilePath)) {
        stackedWidget->setCurrentIndex(1);
    }
}

void MainWindow::handleTestFinished(int score, int total) {
    resultScreen->setResult(score, total);

    QFile file("history.txt");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        QString timestamp = QDateTime::currentDateTime().toString("dd.MM.yy HH:mm");
        out << QString("[%1] %2 | %3 | %4/%5\n")
                   .arg(timestamp, currentStudentName, currentTestName)
                   .arg(score).arg(total);
        file.close();
    }

    menuScreen->loadHistory();
    stackedWidget->setCurrentIndex(2);
}
