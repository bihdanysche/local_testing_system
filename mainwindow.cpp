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
    createTestScreen = new CreateTestScreen(this);
    answersScreen = new AnswersScreen(this);

    stackedWidget->addWidget(menuScreen);
    stackedWidget->addWidget(testScreen);
    stackedWidget->addWidget(resultScreen);
    stackedWidget->addWidget(createTestScreen);
    stackedWidget->addWidget(answersScreen);

    connect(menuScreen, &MenuScreen::startTestRequested, this, &MainWindow::handleStartTest);
    connect(testScreen, &TestScreen::testFinished, this, &MainWindow::handleTestFinished);
    connect(resultScreen, &ResultScreen::restartRequested, this, &MainWindow::goToMenuScreen);
    connect(resultScreen, &ResultScreen::retryRequested, this, &MainWindow::handleRetryTest);
    connect(resultScreen, &ResultScreen::answersRequested, this, &MainWindow::handleShowAnswers);
    connect(menuScreen, &MenuScreen::switchToCreateTest, this, &MainWindow::handleSwitchToNewTest);
    connect(createTestScreen, &CreateTestScreen::backRequested, this, &MainWindow::returnToStart);
    connect(answersScreen, &AnswersScreen::backRequested, this, &MainWindow::returnToResults);

    setFixedSize(850, 500);
}

void MainWindow::returnToResults() {
    stackedWidget->setCurrentIndex(2);
}

void MainWindow::returnToStart() {
    stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow() {}

void MainWindow::goToMenuScreen() {
    menuScreen->loadHistory();
    stackedWidget->setCurrentIndex(0);
}

void MainWindow::handleSwitchToNewTest() {
    stackedWidget->setCurrentIndex(3);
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

void MainWindow::handleShowAnswers() {
    answersScreen->setQuestions(tempQuestions);
    stackedWidget->setCurrentIndex(4);
}

void MainWindow::handleTestFinished(const QList<Question> &questions) {
    int score = 0;
    int total = questions.size();

    tempQuestions = questions;

    for (const Question &q : questions) {
        if (q.choosedIndex == q.correctIndex) score++;
    }

    resultScreen->setResult(score, total, questions);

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
