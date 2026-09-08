#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QString>

class MenuScreen : public QWidget {
    Q_OBJECT
public:
    explicit MenuScreen(QWidget *parent = nullptr);
    void loadHistory();

signals:
    void startTestRequested(const QString &studentName, const QString &filePath, const QString &testName);
    void switchToCreateTest();
private slots:
    void checkReadyToStart();
    void onSelectFileClicked();
    void onStartClicked();
    void onCreateNewTestClicked();
private:
    QLineEdit *nameInput;
    QPushButton *btnStart;
    QPushButton *createNewTest;
    QLabel *selectedFileLabel;
    QLabel *testNameLabel;
    QListWidget *historyList;

    QString selectedFilePath;
    QString selectedTestName;
    bool isFileSelected = false;
};
#endif // MENU_SCREEN_H
