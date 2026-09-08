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
    void testFinished(const QList<Question> &questions);
    // void testFinished(int score, int totalQuestions, QList<Question> questions);

private slots:
    void onAnswerClicked();
    void onBackClicked();

private:
    void displayCurrentQuestion();
    void clearAnswersLayout();

    QLabel *progressLabel;
    QLabel *questionLabel;
    QVBoxLayout *answersLayout;
    QPushButton *backButton;

    QString testTitle;
    QList<Question> questions;

    int currentQuestionIndex = 0;
    // int currentScore = 0;
    // bool prevCorrect;
};
#endif // TEST_SCREEN_H
