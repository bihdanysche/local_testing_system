#include "resultscreen.h"

ResultScreen::ResultScreen(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(10);

    layout->addStretch();

    QLabel *title = new QLabel("Тестування завершено!", this);
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel *scoreLabel = new QLabel("12 / 15", this);
    scoreLabel->setObjectName("scoreLabel");
    scoreLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(scoreLabel);

    QLabel *feedbackLabel = new QLabel("Чудовий результат! Так тримати.", this);
    feedbackLabel->setObjectName("subtitleLabel");
    feedbackLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(feedbackLabel);

    layout->addSpacing(30);

    QPushButton *btnRestart = new QPushButton("Пройти цей тест ще раз", this);
    btnRestart->setObjectName("primaryButton");

    QPushButton *btnMenu = new QPushButton("Повернутися до меню", this);

    layout->addWidget(btnRestart);
    layout->addWidget(btnMenu);

    layout->addStretch();

    connect(btnRestart, &QPushButton::clicked, this, &ResultScreen::restartRequested);
    connect(btnMenu, &QPushButton::clicked, this, &ResultScreen::restartRequested);
}
