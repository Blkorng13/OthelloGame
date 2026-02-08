#ifndef STARTGAMEDIALOG_H
#define STARTGAMEDIALOG_H

#include <QDialog>

namespace Ui {
class StartGameDialog;
}

class StartGameDialog : public QDialog
{
    Q_OBJECT

public:
    explicit StartGameDialog(QWidget *parent = nullptr);
    ~StartGameDialog();

    QString player1Name() const;
    QString player2Name() const;

private slots:
    void on_startButton_clicked();
    void on_cancelButton_clicked();
    void on_rulesButton_clicked();

private:
    Ui::StartGameDialog *ui;
};

#endif // STARTGAMEDIALOG_H
