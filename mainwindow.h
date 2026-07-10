#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

class MenuScreen;
class TestScreen;
class ResultScreen;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void goToMenuScreen();
    void goToTestScreen();
    void goToResultScreen();

private:
    QStackedWidget *stackedWidget;

    MenuScreen *menuScreen;
    TestScreen *testScreen;
    ResultScreen *resultScreen;
};
#endif // MAINWINDOW_H
