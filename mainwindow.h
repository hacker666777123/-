#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QVector>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_generateButton_clicked();
    void on_checkButton_clicked();

private:
    Ui::MainWindow *ui;

    struct Task {
        QString question;
        QString correctAnswer;
        int fromBase;
        int toBase;
        int number;
    };

    Task currentTask;

    void generateNewTask();
    QString convertNumber(int number, int fromBase, int toBase);
    QString numberToString(int number, int base);
    int stringToNumber(const QString &str, int base);
    QString getBaseName(int base);
};

#endif // MAINWINDOW_H
