#ifndef ANSWERSSCREEN_H
#define ANSWERSSCREEN_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QList>

#include "../models/question.h"

class AnswersScreen : public QWidget
{
    Q_OBJECT

public:
    explicit AnswersScreen(QWidget *parent = nullptr);

    void setQuestions(const QList<Question> &questions);

signals:
    void backRequested();

private:
    void updateAnswers();

    QList<Question> questions;

    QLabel *titleLabel;
    QListWidget *answersList;
    QPushButton *backButton;
};

#endif
