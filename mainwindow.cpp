#include "mainwindow.h"

#include "screens/menuscreen.h"
#include "screens/testscreen.h"
#include "screens/resultscreen.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    menuScreen = new MenuScreen(this);
    testScreen = new TestScreen(this);
    resultScreen = new ResultScreen(this);

    stackedWidget->addWidget(menuScreen);
    stackedWidget->addWidget(testScreen);
    stackedWidget->addWidget(resultScreen);

    connect(menuScreen, &MenuScreen::startTestRequested, this, &MainWindow::goToTestScreen);
    connect(testScreen, &TestScreen::testFinished, this, &MainWindow::goToResultScreen);
    connect(resultScreen, &ResultScreen::restartRequested, this, &MainWindow::goToMenuScreen);

    setFixedSize(800, 500);
}

MainWindow::~MainWindow() {}

void MainWindow::goToMenuScreen() {
    stackedWidget->setCurrentIndex(0);
}

void MainWindow::goToTestScreen() {
    stackedWidget->setCurrentIndex(1);
}

void MainWindow::goToResultScreen() {
    stackedWidget->setCurrentIndex(2);
}
