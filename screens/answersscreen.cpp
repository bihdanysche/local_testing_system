#include "answersscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>

AnswersScreen::AnswersScreen(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(40, 30, 40, 30);
    layout->setSpacing(15);

    titleLabel = new QLabel("Перегляд відповідей", this);
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(titleLabel);

    answersList = new QListWidget(this);

    answersList->setStyleSheet(
        "QListWidget {"
        "background-color: #1E1E1E;"
        "border-radius: 6px;"
        "border: 1px solid #444;"
        "padding: 5px;"
        "outline: none;"
        "}"
        "QListWidget::item {"
        "padding: 10px;"
        "border-bottom: 1px solid #333;"
        "color: white;"
        "}"
        );

    layout->addWidget(answersList);

    QHBoxLayout *bottomLayout = new QHBoxLayout();

    backButton = new QPushButton("← Назад", this);
    backButton->setMinimumHeight(45);

    bottomLayout->addWidget(backButton);
    bottomLayout->addStretch();

    layout->addLayout(bottomLayout);

    connect(
        backButton,
        &QPushButton::clicked,
        this,
        &AnswersScreen::backRequested
        );
}

void AnswersScreen::setQuestions(const QList<Question> &newQuestions)
{
    questions = newQuestions;
    updateAnswers();
}

void AnswersScreen::updateAnswers()
{
    answersList->clear();

    for (int i = 0; i < questions.size(); ++i) {
        const Question &question = questions[i];
        bool isCorrect =
            question.choosedIndex == question.correctIndex;
        QString status;
        if (isCorrect) {
            status = "Правильно!";
        } else {
            status = "Неправильно.";
        }

        QListWidgetItem *questionItem =
            new QListWidgetItem(
                QString("%1. %2 — %3")
                    .arg(i + 1)
                    .arg(question.text)
                    .arg(status)
                );

        answersList->addItem(questionItem);

        for (int j = 0; j < question.options.size(); ++j) {
            QString prefix;

            if (j == question.correctIndex) {
                prefix = "✓";
            } else if (j == question.choosedIndex) {
                prefix = "✗";
            } else {
                prefix = " ";
            }

            QString optionText =
                QString("    %1 %2")
                    .arg(prefix)
                    .arg(question.options[j]);

            QListWidgetItem *optionItem =
                new QListWidgetItem(optionText);

            answersList->addItem(optionItem);
        }

        answersList->addItem("");
    }
}
