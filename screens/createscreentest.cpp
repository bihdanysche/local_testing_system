#include "createscreentest.h"

#include <QFileDialog>
#include <QFile>
#include <QMessageBox>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

CreateTestScreen::CreateTestScreen(QWidget *parent)
    : QWidget(parent)
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    mainLayout->setContentsMargins(40, 30, 40, 40);
    mainLayout->setSpacing(25);

    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(10);

    QLabel *title = new QLabel("Створення тесту", this);
    title->setObjectName("titleLabel");
    title->setMinimumHeight(45);

    leftLayout->addWidget(title);

    QLabel *testNameLabel = new QLabel("Назва тесту:", this);
    testNameLabel->setObjectName("subtitleLabel");

    leftLayout->addWidget(testNameLabel);

    testNameInput = new QLineEdit(this);
    testNameInput->setPlaceholderText("Наприклад: Муніципальні інформаційні системи");
    testNameInput->setMinimumHeight(40);

    leftLayout->addWidget(testNameInput);

    leftLayout->addSpacing(10);

    QLabel *questionLabel = new QLabel("Питання:", this);
    questionLabel->setObjectName("subtitleLabel");

    leftLayout->addWidget(questionLabel);

    questionInput = new QTextEdit(this);
    questionInput->setPlaceholderText("Введіть текст питання...");
    questionInput->setMinimumHeight(100);

    leftLayout->addWidget(questionInput);

    QLabel *answersLabel = new QLabel("Варіанти відповідей:", this);
    answersLabel->setObjectName("subtitleLabel");

    leftLayout->addWidget(answersLabel);

    QHBoxLayout *option1Layout = new QHBoxLayout();

    correct1Radio = new QRadioButton(this);
    correct1Radio->setToolTip("Правильна відповідь");

    option1Input = new QLineEdit(this);
    option1Input->setPlaceholderText("Варіант 1");
    option1Input->setMinimumHeight(35);

    option1Layout->addWidget(correct1Radio);
    option1Layout->addWidget(option1Input);

    leftLayout->addLayout(option1Layout);

    QHBoxLayout *option2Layout = new QHBoxLayout();

    correct2Radio = new QRadioButton(this);
    correct2Radio->setToolTip("Правильна відповідь");

    option2Input = new QLineEdit(this);
    option2Input->setPlaceholderText("Варіант 2");
    option2Input->setMinimumHeight(35);

    option2Layout->addWidget(correct2Radio);
    option2Layout->addWidget(option2Input);

    leftLayout->addLayout(option2Layout);

    QHBoxLayout *option3Layout = new QHBoxLayout();

    correct3Radio = new QRadioButton(this);
    correct3Radio->setToolTip("Правильна відповідь");

    option3Input = new QLineEdit(this);
    option3Input->setPlaceholderText("Варіант 3");
    option3Input->setMinimumHeight(35);

    option3Layout->addWidget(correct3Radio);
    option3Layout->addWidget(option3Input);

    leftLayout->addLayout(option3Layout);

    QHBoxLayout *option4Layout = new QHBoxLayout();

    correct4Radio = new QRadioButton(this);
    correct4Radio->setToolTip("Правильна відповідь");

    option4Input = new QLineEdit(this);
    option4Input->setPlaceholderText("Варіант 4");
    option4Input->setMinimumHeight(35);

    option4Layout->addWidget(correct4Radio);
    option4Layout->addWidget(option4Input);

    leftLayout->addLayout(option4Layout);

    correctButtonGroup = new QButtonGroup(this);

    correctButtonGroup->addButton(correct1Radio, 0);
    correctButtonGroup->addButton(correct2Radio, 1);
    correctButtonGroup->addButton(correct3Radio, 2);
    correctButtonGroup->addButton(correct4Radio, 3);

    correct1Radio->setChecked(true);

    QHBoxLayout *buttonsLayout = new QHBoxLayout();

    buttonsLayout->setSpacing(12);

    addQuestionButton = new QPushButton("Додати питання", this);
    removeQuestionButton = new QPushButton("Видалити питання", this);

    addQuestionButton->setMinimumHeight(40);
    removeQuestionButton->setMinimumHeight(40);

    addQuestionButton->setMinimumWidth(160);
    removeQuestionButton->setMinimumWidth(160);

    buttonsLayout->addWidget(addQuestionButton);
    buttonsLayout->addWidget(removeQuestionButton);
    buttonsLayout->addStretch();

    leftLayout->addLayout(buttonsLayout);
    leftLayout->addSpacing(20);

    leftLayout->addStretch();

    QHBoxLayout *bottomLayout = new QHBoxLayout();

    backButton = new QPushButton("Назад", this);
    saveButton = new QPushButton("Зберегти тест", this);

    backButton->setMinimumHeight(45);
    saveButton->setMinimumHeight(45);

    saveButton->setObjectName("primaryButton");

    bottomLayout->addWidget(backButton);
    bottomLayout->addStretch();
    bottomLayout->addWidget(saveButton);

    leftLayout->addLayout(bottomLayout);

    QVBoxLayout *rightLayout = new QVBoxLayout();

    QLabel *questionsTitle = new QLabel("Питання тесту", this);
    questionsTitle->setObjectName("titleLabel");
    questionsTitle->setMinimumHeight(45);

    rightLayout->addWidget(questionsTitle);

    questionList = new QListWidget(this);

    questionList->setStyleSheet(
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

    rightLayout->addWidget(questionList);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 1);

    connect(
        addQuestionButton,
        &QPushButton::clicked,
        this,
        &CreateTestScreen::addQuestion
        );

    connect(
        removeQuestionButton,
        &QPushButton::clicked,
        this,
        &CreateTestScreen::removeQuestion
        );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &CreateTestScreen::saveTest
        );

    connect(
        backButton,
        &QPushButton::clicked,
        this,
        &CreateTestScreen::backRequested
        );

    connect(
        questionList,
        &QListWidget::currentRowChanged,
        this,
        &CreateTestScreen::onQuestionSelected
        );

    removeQuestionButton->setEnabled(false);
}

void CreateTestScreen::addQuestion()
{
    if (!saveCurrentQuestion()) {
        return;
    }

    QuestionData question;

    question.questionText =
        questionInput->toPlainText().trimmed();

    question.options = QStringList()
                       << option1Input->text().trimmed()
                       << option2Input->text().trimmed()
                       << option3Input->text().trimmed()
                       << option4Input->text().trimmed();

    question.correctIndex =
        correctButtonGroup->checkedId();

    questions.append(question);

    updateQuestionList();

    currentQuestionIndex = questions.size() - 1;

    questionList->setCurrentRow(currentQuestionIndex);

    resetEditor();
}

void CreateTestScreen::removeQuestion()
{
    int row = questionList->currentRow();

    if (row < 0 || row >= questions.size()) {
        return;
    }

    QMessageBox::StandardButton result =
        QMessageBox::question(
            this,
            "Видалити питання",
            "Ви впевнені, що хочете видалити це питання?",
            QMessageBox::Yes | QMessageBox::No
            );

    if (result != QMessageBox::Yes) {
        return;
    }

    questions.removeAt(row);

    updateQuestionList();

    if (questions.isEmpty()) {
        currentQuestionIndex = -1;
        resetEditor();
        removeQuestionButton->setEnabled(false);
        return;
    }

    int newIndex = qMin(row, questions.size() - 1);

    questionList->setCurrentRow(newIndex);
}

bool CreateTestScreen::saveCurrentQuestion()
{
    QString questionText =
        questionInput->toPlainText().trimmed();

    QStringList options = {
        option1Input->text().trimmed(),
        option2Input->text().trimmed(),
        option3Input->text().trimmed(),
        option4Input->text().trimmed()
    };

    if (questionText.isEmpty()) {
        return false;
    }

    for (const QString &option : options) {
        if (option.isEmpty()) {
            return false;
        }
    }

    if (correctButtonGroup->checkedId() < 0) {
        return false;
    }

    if (currentQuestionIndex >= 0 &&
        currentQuestionIndex < questions.size()) {
        questions[currentQuestionIndex].questionText =
            questionText;
        questions[currentQuestionIndex].options =
            options;
        questions[currentQuestionIndex].correctIndex =
            correctButtonGroup->checkedId();
        updateQuestionList();
        return true;
    }

    return true;
}

void CreateTestScreen::updateQuestionList()
{
    questionList->clear();

    for (int i = 0; i < questions.size(); ++i) {
        QString text = questions[i].questionText;
        if (text.length() > 45) {
            text = text.left(45) + "...";
        }
        questionList->addItem(
            QString("%1. %2")
                .arg(i + 1)
                .arg(text)
            );
    }

    removeQuestionButton->setEnabled(!questions.isEmpty());
}

void CreateTestScreen::onQuestionSelected(int row)
{
    if (row < 0 || row >= questions.size()) {
        return;
    }

    if (currentQuestionIndex >= 0 &&
        currentQuestionIndex < questions.size()) {
        saveCurrentQuestion();
    }

    currentQuestionIndex = row;
    loadQuestionToEditor(row);
}

void CreateTestScreen::loadQuestionToEditor(int index)
{
    if (index < 0 || index >= questions.size()) {
        return;
    }

    const QuestionData &question = questions[index];

    questionInput->setPlainText(question.questionText);

    option1Input->setText(question.options.value(0));
    option2Input->setText(question.options.value(1));
    option3Input->setText(question.options.value(2));
    option4Input->setText(question.options.value(3));

    switch (question.correctIndex) {

    case 0:
        correct1Radio->setChecked(true);
        break;

    case 1:
        correct2Radio->setChecked(true);
        break;

    case 2:
        correct3Radio->setChecked(true);
        break;

    case 3:
        correct4Radio->setChecked(true);
        break;

    default:
        correct1Radio->setChecked(true);
        break;
    }
}

void CreateTestScreen::resetEditor()
{
    questionInput->clear();

    option1Input->clear();
    option2Input->clear();
    option3Input->clear();
    option4Input->clear();

    correct1Radio->setChecked(true);
}

void CreateTestScreen::saveTest() {
    if (currentQuestionIndex >= 0 &&
        currentQuestionIndex < questions.size()) {

        if (!saveCurrentQuestion()) {
            QMessageBox::warning(
                this,
                "Помилка",
                "Поточне питання заповнене неправильно."
                );

            return;
        }
    }

    QString testName =
        testNameInput->text().trimmed();

    if (testName.isEmpty()) {
        QMessageBox::warning(
            this,
            "Помилка",
            "Введіть назву тесту."
            );

        return;
    }

    if (questions.isEmpty()) {
        QMessageBox::warning(
            this,
            "Помилка",
            "Додайте хоча б одне питання."
            );

        return;
    }

    QJsonObject root;

    root["testName"] = testName;

    QJsonArray questionsArray;

    for (const QuestionData &question : questions) {

        QJsonObject questionObject;

        questionObject["questionText"] =
            question.questionText;

        QJsonArray optionsArray;

        for (const QString &option : question.options) {
            optionsArray.append(option);
        }

        questionObject["options"] = optionsArray;

        questionObject["correctIndex"] =
            question.correctIndex;

        questionsArray.append(questionObject);
    }

    root["questions"] = questionsArray;

    QJsonDocument document(root);

    QString filePath =
        QFileDialog::getSaveFileName(
            this,
            "Зберегти тест",
            testName + ".json",
            "JSON Files (*.json)"
            );

    if (filePath.isEmpty()) {
        return;
    }

    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(
            this,
            "Помилка",
            "Не вдалося зберегти файл."
            );
        return;
    }

    file.write(
        document.toJson(QJsonDocument::Indented)
        );

    file.close();

    QMessageBox::information(
        this,
        "Тест створено",
        QString("Тест успішно збережено:\n%1")
            .arg(filePath)
        );
}
