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

    scoreLabel = new QLabel("0 / 0", this);
    scoreLabel->setObjectName("scoreLabel");
    scoreLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(scoreLabel);

    feedbackLabel = new QLabel("", this);
    feedbackLabel->setObjectName("subtitleLabel");
    feedbackLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(feedbackLabel);

    layout->addSpacing(30);

    QPushButton *btnAnswers = new QPushButton("Переглянути відповіді", this);
    btnAnswers->setObjectName("secondaryButton");
    layout->addWidget(btnAnswers);

    QPushButton *btnRetry = new QPushButton("Спробувати знову", this);
    btnRetry->setObjectName("primaryButton");
    layout->addWidget(btnRetry);

    QPushButton *btnMenu = new QPushButton("Повернутися до меню", this);
    layout->addWidget(btnMenu);

    layout->addStretch();

    connect(btnAnswers, &QPushButton::clicked, this, &ResultScreen::answersRequested);
    connect(btnRetry, &QPushButton::clicked, this, &ResultScreen::retryRequested);
    connect(btnMenu, &QPushButton::clicked, this, &ResultScreen::restartRequested);
}

void ResultScreen::setResult(int score, int total, const QList<Question> &questions) {
    scoreLabel->setText(QString("%1 / %2").arg(score).arg(total));

    double percentage = (double)score / total * 100.0;
    if (percentage >= 90) {
        feedbackLabel->setText("Відмінно! Ви чудово впоралися.");
        scoreLabel->setStyleSheet("color: #198754; font-size: 60px; font-weight: bold;");
    } else if (percentage >= 70) {
        feedbackLabel->setText("Добре! Хороший результат.");
        scoreLabel->setStyleSheet("color: #0D6EFD; font-size: 60px; font-weight: bold;");
    } else if (percentage >= 50) {
        feedbackLabel->setText("Задовільно. Можна краще.");
        scoreLabel->setStyleSheet("color: #FFC107; font-size: 60px; font-weight: bold;");
    } else {
        feedbackLabel->setText("Незадовільно. Спробуйте ще раз.");
        scoreLabel->setStyleSheet("color: #DC3545; font-size: 60px; font-weight: bold;");
    }
}
