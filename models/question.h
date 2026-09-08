#ifndef QUESTION_H
#define QUESTION_H

#include <QString>
#include <QStringList>

struct Question {
    QString text;
    QStringList options;
    int correctIndex;
    bool choosedIndex;
};

#endif // QUESTION_H
