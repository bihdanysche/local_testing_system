#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QString>
#include <QList>
#include "./screens/menuscreen.h"
#include "./screens/testscreen.h"
#include "./screens/resultscreen.h"
#include "./screens/createscreentest.h"
#include "./screens/answersscreen.h"
#include "./models/question.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void goToMenuScreen();
    void handleStartTest(const QString &studentName, const QString &filePath, const QString &testName);
    void handleTestFinished(const QList<Question> &questions);
    void handleRetryTest();
    void handleShowAnswers();
    void handleSwitchToNewTest();
    void returnToStart();
    void returnToResults();

private:
    QStackedWidget *stackedWidget;
    MenuScreen *menuScreen;
    TestScreen *testScreen;
    ResultScreen *resultScreen;
    CreateTestScreen *createTestScreen;
    AnswersScreen *answersScreen;

    QString currentStudentName;
    QString currentTestName;
    QString currentFilePath;

    QList<Question> tempQuestions;
};
#endif // MAIN_WINDOW_H
