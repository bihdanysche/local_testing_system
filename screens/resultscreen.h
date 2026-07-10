#ifndef RESULTSCREEN_H
#define RESULTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

class ResultScreen: public QWidget
{
    Q_OBJECT
public:
    ResultScreen(QWidget *parent = nullptr);
signals:
    void restartRequested();
};

#endif // RESULTSCREEN_H
