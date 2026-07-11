#ifndef TESTSCREEN_H
#define TESTSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QList>
#include "../models/question.h"

class TestScreen : public QWidget {
    Q_OBJECT
public:
    explicit TestScreen(QWidget *parent = nullptr);
    bool loadTestFromJson(const QString &filePath);

signals:
    void testFinished(int score, int totalQuestions);

private slots:
    void onAnswerClicked();

private:
    void displayCurrentQuestion();
    void clearAnswersLayout();

    QLabel *progressLabel;
    QLabel *questionLabel;
    QVBoxLayout *answersLayout;

    QString testTitle;
    QList<Question> questions;
    int currentQuestionIndex = 0;
    int currentScore = 0;
};
#endif // TEST_SCREEN_H
