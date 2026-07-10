#include "menuscreen.h"

MenuScreen::MenuScreen(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(40, 30, 40, 40);
    mainLayout->setSpacing(30);

    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(8);

    QLabel *title = new QLabel("Локальна система\nтестування", this);
    title->setObjectName("titleLabel");
    title->setMinimumHeight(80);
    leftLayout->addWidget(title);

    leftLayout->addSpacing(10);

    QLabel *nameLabel = new QLabel("Ваше ім'я:", this);
    nameLabel->setObjectName("subtitleLabel");
    leftLayout->addWidget(nameLabel);

    nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText("Прізвище та ім'я...");
    nameInput->setMinimumHeight(45);
    nameInput->setStyleSheet("padding: 10px; font-size: 14px; border-radius: 6px; background-color: #1E1E1E; border: 1px solid #444; color: white;");
    leftLayout->addWidget(nameInput);

    leftLayout->addSpacing(15);

    QLabel *fileInfoLabel = new QLabel("Файл тесту:", this);
    fileInfoLabel->setObjectName("subtitleLabel");
    leftLayout->addWidget(fileInfoLabel);

    QPushButton *btnSelectFile = new QPushButton("Огляд...", this);
    btnSelectFile->setMinimumHeight(40);
    leftLayout->addWidget(btnSelectFile);

    selectedFileLabel = new QLabel("Файл не обрано", this);
    selectedFileLabel->setStyleSheet("color: #dc3545; font-size: 12px;");
    leftLayout->addWidget(selectedFileLabel);

    testNameLabel = new QLabel("", this);
    testNameLabel->setStyleSheet("color: #0D6EFD; font-weight: bold; font-size: 15px;");
    leftLayout->addWidget(testNameLabel);

    leftLayout->addStretch();

    btnStart = new QPushButton("Почати тест", this);
    btnStart->setObjectName("primaryButton");
    btnStart->setMinimumHeight(50);
    btnStart->setEnabled(false);
    leftLayout->addWidget(btnStart);

    QVBoxLayout *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(10);

    QLabel *historyTitle = new QLabel("Історія", this);
    historyTitle->setObjectName("titleLabel");
    historyTitle->setMinimumHeight(35);
    rightLayout->addWidget(historyTitle);

    historyList = new QListWidget(this);
    historyList->setStyleSheet(
        "QListWidget { background-color: #1E1E1E; border-radius: 6px; border: 1px solid #444; padding: 5px; outline: none; }"
        "QListWidget::item { padding: 10px; border-bottom: 1px solid #333; color: white; }"
        );

    historyList->addItem("[16.07.26 14:20] Іванов Іван | Основи ООП | 14/15");
    historyList->addItem("[17.07.26 09:15] Петренко А. | Фізика | 8/10");

    rightLayout->addWidget(historyList);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 1);

    connect(nameInput, &QLineEdit::textChanged, this, &MenuScreen::checkReadyToStart);

    connect(btnSelectFile, &QPushButton::clicked, this, [this]() {
        isFileSelected = true;
        selectedFileLabel->setText("C:/tests/oop_test.json");
        selectedFileLabel->setStyleSheet("color: #888; font-size: 12px;");
        testNameLabel->setText("Тест: Основи ООП (15 питань)");
        checkReadyToStart();
    });

    connect(btnStart, &QPushButton::clicked, this, &MenuScreen::startTestRequested);
}

void MenuScreen::checkReadyToStart() {
    bool isNameEntered = !nameInput->text().trimmed().isEmpty();
    btnStart->setEnabled(isNameEntered && isFileSelected);
}
