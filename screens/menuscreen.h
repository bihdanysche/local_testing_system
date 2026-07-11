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

private slots:
    void checkReadyToStart();
    void onSelectFileClicked();
    void onStartClicked();

private:
    QLineEdit *nameInput;
    QPushButton *btnStart;
    QLabel *selectedFileLabel;
    QLabel *testNameLabel;
    QListWidget *historyList;

    QString selectedFilePath;
    QString selectedTestName;
    bool isFileSelected = false;
};
#endif // MENU_SCREEN_H
