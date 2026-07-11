#include "testscreen.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

TestScreen::TestScreen(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 20, 30, 30);
    mainLayout->setSpacing(15);

    progressLabel = new QLabel("Питання 0 з 0", this);
    progressLabel->setObjectName("subtitleLabel");
    progressLabel->setAlignment(Qt::AlignRight);
    mainLayout->addWidget(progressLabel);

    questionLabel = new QLabel("Завантаження...", this);
    questionLabel->setObjectName("questionCard");
    questionLabel->setWordWrap(true);
    questionLabel->setAlignment(Qt::AlignCenter);

    QSizePolicy policy = questionLabel->sizePolicy();
    policy.setVerticalPolicy(QSizePolicy::Expanding);
    questionLabel->setSizePolicy(policy);
    mainLayout->addWidget(questionLabel);

    mainLayout->addSpacing(10);

    answersLayout = new QVBoxLayout();
    answersLayout->setSpacing(10);
    mainLayout->addLayout(answersLayout);
}

bool TestScreen::loadTestFromJson(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QByteArray rawData = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(rawData);
    if (doc.isNull() || !doc.isObject()) {
        return false;
    }

    QJsonObject rootObj = doc.object();
    testTitle = rootObj["testName"].toString();
    QJsonArray jsonQuestions = rootObj["questions"].toArray();

    questions.clear();
    currentQuestionIndex = 0;
    currentScore = 0;

    for (int i = 0; i < jsonQuestions.size(); ++i) {
        QJsonObject qObj = jsonQuestions[i].toObject();
        Question q;
        q.text = qObj["questionText"].toString();
        q.correctIndex = qObj["correctIndex"].toInt();

        QJsonArray optionsArray = qObj["options"].toArray();
        for (int j = 0; j < optionsArray.size(); ++j) {
            q.options.append(optionsArray[j].toString());
        }
        questions.append(q);
    }

    if (!questions.isEmpty()) {
        displayCurrentQuestion();
        return true;
    }
    return false;
}

void TestScreen::displayCurrentQuestion() {
    if (currentQuestionIndex >= questions.size()) {
        emit testFinished(currentScore, questions.size());
        return;
    }

    const Question &q = questions[currentQuestionIndex];

    progressLabel->setText(QString("Питання %1 з %2").arg(currentQuestionIndex + 1).arg(questions.size()));
    questionLabel->setText(q.text);

    clearAnswersLayout();

    for (int i = 0; i < q.options.size(); ++i) {
        QPushButton *btn = new QPushButton(q.options[i], this);
        btn->setObjectName("answerButton");
        btn->setMinimumHeight(55);
        btn->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);

        btn->setProperty("answerIndex", i);

        connect(btn, &QPushButton::clicked, this, &TestScreen::onAnswerClicked);
        answersLayout->addWidget(btn);
    }
}

void TestScreen::onAnswerClicked() {
    QPushButton *clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    int chosenIndex = clickedBtn->property("answerIndex").toInt();
    int correctIndex = questions[currentQuestionIndex].correctIndex;

    if (chosenIndex == correctIndex) {
        currentScore++;
    }

    currentQuestionIndex++;
    displayCurrentQuestion();
}

void TestScreen::clearAnswersLayout() {
    QLayoutItem *child;
    while ((child = answersLayout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            delete child->widget();
        }
        delete child;
    }
}
