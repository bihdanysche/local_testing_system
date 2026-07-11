#ifndef RESULTSCREEN_H
#define RESULTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

class ResultScreen : public QWidget {
    Q_OBJECT
public:
    explicit ResultScreen(QWidget *parent = nullptr);
    void setResult(int score, int total);

signals:
    void restartRequested();
    void retryRequested();

private:
    QLabel *scoreLabel;
    QLabel *feedbackLabel;
};
#endif // RESULT_SCREEN_H
