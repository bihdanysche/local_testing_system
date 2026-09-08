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

    QHBoxLayout *topLayout = new QHBoxLayout();

    backButton = new QPushButton(this);
    backButton->setText("Повернутись назад");
    topLayout->addWidget(backButton);
    topLayout->addStretch();

    progressLabel = new QLabel("Питання 0 з 0", this);
    progressLabel->setObjectName("subtitleLabel");
    progressLabel->setAlignment(Qt::AlignRight);
    topLayout->addWidget(progressLabel);

    mainLayout->addLayout(topLayout);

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

    connect(backButton, &QPushButton::clicked, this, &TestScreen::onBackClicked);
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

    for (int i = 0; i < jsonQuestions.size(); ++i) {
        QJsonObject qObj = jsonQuestions[i].toObject();
        Question q;
        q.text = qObj["questionText"].toString();
        q.correctIndex = qObj["correctIndex"].toInt();
        q.choosedIndex = -1;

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
        // int score = 0;
        // for (const Question &q : questions) {
        //     if (q.choosedIndex == q.correctIndex) score++;
        // }
        // emit testFinished(score, questions.size(), questions);
        emit testFinished(questions);
        return;
    }

    const Question &q = questions[currentQuestionIndex];

    progressLabel->setText(QString("Питання %1 з %2").arg(currentQuestionIndex + 1).arg(questions.size()));
    questionLabel->setText(q.text);

    clearAnswersLayout();

    backButton->setVisible(currentQuestionIndex > 0);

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
    questions[currentQuestionIndex].choosedIndex = chosenIndex;

    currentQuestionIndex++;
    displayCurrentQuestion();
}

void TestScreen::onBackClicked() {
    if (currentQuestionIndex <= 0) return;
    currentQuestionIndex -= 1;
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
