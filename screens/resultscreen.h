#ifndef RESULTSCREEN_H
#define RESULTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QList>
#include "../models/question.h"

class ResultScreen : public QWidget {
    Q_OBJECT
public:
    explicit ResultScreen(QWidget *parent = nullptr);
    void setResult(int score, int total, const QList<Question> &questions);

signals:
    void restartRequested();
    void retryRequested();
    void answersRequested();

private:
    QLabel *scoreLabel;
    QLabel *feedbackLabel;
};
#endif // RESULT_SCREEN_H
