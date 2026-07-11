#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QString>
#include "./screens/menuscreen.h"
#include "./screens/testscreen.h"
#include "./screens/resultscreen.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void goToMenuScreen();
    void handleStartTest(const QString &studentName, const QString &filePath, const QString &testName);
    void handleTestFinished(int score, int total);
    void handleRetryTest();

private:
    QStackedWidget *stackedWidget;
    MenuScreen *menuScreen;
    TestScreen *testScreen;
    ResultScreen *resultScreen;

    QString currentStudentName;
    QString currentTestName;
    QString currentFilePath;
};
#endif // MAIN_WINDOW_H
