#ifndef TESTSCREEN_H
#define TESTSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

class TestScreen : public QWidget
{
    Q_OBJECT
public:
    TestScreen(QWidget *parent = nullptr);
signals:
    void testFinished();
};

#endif // TESTSCREEN_H
