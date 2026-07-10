#include "testscreen.h"

TestScreen::TestScreen(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 20, 30, 30);
    layout->setSpacing(15);

    QLabel *progressLabel = new QLabel("Питання 4 з 15", this);
    progressLabel->setObjectName("subtitleLabel");
    progressLabel->setAlignment(Qt::AlignRight);
    layout->addWidget(progressLabel);

    QLabel *questionLabel = new QLabel(
        "Що з наведеного є правильною властивістю інкапсуляції в ООП?\n\n"
        "Оберіть найбільш точний варіант з наведених нижче.", this);
    questionLabel->setObjectName("questionCard");
    questionLabel->setWordWrap(true);
    questionLabel->setAlignment(Qt::AlignCenter);

    QSizePolicy policy = questionLabel->sizePolicy();
    policy.setVerticalPolicy(QSizePolicy::Expanding);
    questionLabel->setSizePolicy(policy);

    layout->addWidget(questionLabel);

    layout->addSpacing(10);

    QStringList answers = {
        "A) Здатність об'єкта приховувати свій внутрішній стан",
        "B) Створення нового класу на базі існуючого",
        "C) Можливість функцій мати однакові імена",
        "D) Використання вказівників на базові класи"
    };

    for (const QString &ans : answers) {
        QPushButton *btn = new QPushButton(ans, this);
        btn->setObjectName("answerButton");
        btn->setMinimumHeight(55);

        btn->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);

        layout->addWidget(btn);

        connect(btn, &QPushButton::clicked, this, &TestScreen::testFinished);
    }
}
