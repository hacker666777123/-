#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QTime>
#include <stdlib.h>
#include <time.h>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Initialize random seed
    qsrand(QTime::currentTime().msec());

    // Set initial values
    ui->answerLineEdit->clear();
    ui->resultLabel->clear();

    // Generate first task
    generateNewTask();
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::convertNumber(int number, int fromBase, int toBase)
{
    // First convert to decimal (if not already decimal)
    int decimalNumber;

    if (fromBase == 10) {
        decimalNumber = number;
    } else {
        // Convert number from 'fromBase' to decimal
        QString numStr = numberToString(number, fromBase);
        decimalNumber = stringToNumber(numStr, fromBase);
    }

    // Convert from decimal to target base
    if (toBase == 10) {
        return QString::number(decimalNumber);
    } else {
        return numberToString(decimalNumber, toBase);
    }
}

QString MainWindow::numberToString(int number, int base)
{
    if (number == 0) return "0";

    QString result;
    int temp = number;

    while (temp > 0) {
        int remainder = temp % base;
        if (remainder < 10) {
            result.prepend(QChar('0' + remainder));
        } else {
            result.prepend(QChar('A' + remainder - 10));
        }
        temp /= base;
    }

    return result;
}

int MainWindow::stringToNumber(const QString &str, int base)
{
    int result = 0;
    for (int i = 0; i < str.length(); ++i) {
        QChar ch = str[i];
        int digit;

        if (ch >= '0' && ch <= '9') {
            digit = ch.unicode() - '0';
        } else if (ch >= 'A' && ch <= 'F') {
            digit = 10 + (ch.unicode() - 'A');
        } else if (ch >= 'a' && ch <= 'f') {
            digit = 10 + (ch.unicode() - 'a');
        } else {
            return 0;
        }

        result = result * base + digit;
    }
    return result;
}

QString MainWindow::getBaseName(int base)
{
    switch(base) {
        case 2: return "binary";
        case 8: return "octal";
        case 10: return "decimal";
        case 16: return "hexadecimal";
        default: return "unknown";
    }
}

void MainWindow::on_generateButton_clicked()
{
    generateNewTask();
}

void MainWindow::on_checkButton_clicked()
{
    QString userAnswer = ui->answerLineEdit->text().toUpper().trimmed();

    if (userAnswer.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter your answer!");
        return;
    }

    if (userAnswer == currentTask.correctAnswer) {
        ui->resultLabel->setStyleSheet("color: green; font-weight: bold;");
        ui->resultLabel->setText("? Correct! Great job!");
        QMessageBox::information(this, "Result", "Correct! ?");
        generateNewTask(); // Automatically generate next task
    } else {
        ui->resultLabel->setStyleSheet("color: red; font-weight: bold;");
        ui->resultLabel->setText(QString("? Incorrect. Correct answer: %1").arg(currentTask.correctAnswer));

        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Result",
            QString("Incorrect. Correct answer: %1\n\nDo you want to try the next task?")
            .arg(currentTask.correctAnswer),
            QMessageBox::Yes | QMessageBox::No
        );

        if (reply == QMessageBox::Yes) {
            generateNewTask();
        } else {
            ui->answerLineEdit->clear();
            ui->answerLineEdit->setFocus();
        }
    }
}

void MainWindow::generateNewTask()
{
    // Available number systems
    QVector<int> bases;
    bases.append(2);
    bases.append(8);
    bases.append(10);
    bases.append(16);

    // Randomly select source and target systems (must be different)
    int fromBaseIndex = qrand() % bases.size();
    int toBaseIndex;

    do {
        toBaseIndex = qrand() % bases.size();
    } while (fromBaseIndex == toBaseIndex);

    int fromBase = bases[fromBaseIndex];
    int toBase = bases[toBaseIndex];

    // Generate random number (from 1 to 255 for convenience)
    int number = (qrand() % 255) + 1;

    // Convert number to string for display
    QString numberStr = numberToString(number, fromBase);

    // Get correct answer
    QString correctAnswer = convertNumber(number, fromBase, toBase);

    // Save the task
    currentTask.question = QString("Convert the number %1 from %2 to %3 number system")
                           .arg(numberStr, getBaseName(fromBase), getBaseName(toBase));
    currentTask.correctAnswer = correctAnswer;
    currentTask.fromBase = fromBase;
    currentTask.toBase = toBase;
    currentTask.number = number;

    // Display the task
    ui->questionLabel->setText(currentTask.question);
    ui->answerLineEdit->clear();
    ui->resultLabel->clear();
    ui->answerLineEdit->setFocus();

    // Add hint in status bar
    statusBar()->showMessage("New task! Enter your answer below.", 3000);
}
