#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

class MenuScreen : public QWidget {
    Q_OBJECT
public:
    explicit MenuScreen(QWidget *parent = nullptr);

signals:
    void startTestRequested();

private slots:
    void checkReadyToStart();

private:
    QLineEdit *nameInput;
    QPushButton *btnStart;
    QLabel *selectedFileLabel;
    QLabel *testNameLabel;
    QListWidget *historyList;

    bool isFileSelected = false;
};
#endif // MENUSCREEN_H
