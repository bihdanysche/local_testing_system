#ifndef CREATETESTSCREEN_H
#define CREATETESTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QRadioButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QButtonGroup>
#include <QListWidget>
#include <QString>

class CreateTestScreen : public QWidget
{
    Q_OBJECT

public:
    explicit CreateTestScreen(QWidget *parent = nullptr);

signals:
    void backRequested();

private slots:
    void addQuestion();
    void removeQuestion();
    void saveTest();
    void onQuestionSelected(int row);

private:
    struct QuestionData {
        QString questionText;
        QStringList options;
        int correctIndex;
    };

    void updateQuestionList();
    void loadQuestionToEditor(int index);
    bool saveCurrentQuestion();
    void resetEditor();

    QLineEdit *testNameInput;

    QTextEdit *questionInput;

    QLineEdit *option1Input;
    QLineEdit *option2Input;
    QLineEdit *option3Input;
    QLineEdit *option4Input;

    QRadioButton *correct1Radio;
    QRadioButton *correct2Radio;
    QRadioButton *correct3Radio;
    QRadioButton *correct4Radio;

    QButtonGroup *correctButtonGroup;

    QListWidget *questionList;

    QPushButton *addQuestionButton;
    QPushButton *removeQuestionButton;
    QPushButton *saveButton;
    QPushButton *backButton;

    QVector<QuestionData> questions;

    int currentQuestionIndex = -1;
};

#endif // CREATETESTSCREEN_H
