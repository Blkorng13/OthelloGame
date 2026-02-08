#include "startgamedialog.h"
#include "ui_startgamedialog.h"
#include <QMessageBox>
#include <QCoreApplication> //for exiting the whole program

StartGameDialog::StartGameDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::StartGameDialog)
{
    ui->setupUi(this);

    //set dialog window title
    setWindowTitle("Ready to play Othello?");

    //set player name defaults
    // Optional: set defaults
    ui->player1LineEdit->setText("Player 1 - Black");
    ui->player2LineEdit->setText("Player 2 - White");
}

StartGameDialog::~StartGameDialog()
{
    delete ui;
}
QString StartGameDialog::player1Name() const
{
    return ui->player1LineEdit->text();
}

QString StartGameDialog::player2Name() const
{
    return ui->player2LineEdit->text();
}
void StartGameDialog::on_startButton_clicked()
{
    //grab trimmed names
    QString p1= ui->player1LineEdit->text().trimmed();
    QString p2= ui->player2LineEdit->text().trimmed();

    //if user deleted a name, fall back to default
    if (p1.isEmpty()) {
        p1="Player 1 - Black";
        ui->player1LineEdit->setText(p1);
    }
    if (p2.isEmpty()) {
        p2="Player 2 - White";
        ui->player2LineEdit->setText(p2);
    }

    //prevent both players from having the same name
    if (p1 == p2) {
        QMessageBox::warning(this, "Invalid Names",
            "Player 1 and Player 2 must have different names.");
        return;} //keep the dialog open


    //all good → close dialog with Acceptedmed names

    accept(); //closes dialog with result = QDialog::Accepted
}

void StartGameDialog::on_cancelButton_clicked()
{

    QCoreApplication::quit(); //closes program
}

void StartGameDialog::on_rulesButton_clicked()
{
    QString rulesText =
        "Othello Rules\n"
        "\n"
        "• Black moves first.\n"
        "• Players take turns placing one disk of their color on an empty square.\n"
        "• A move is only valid if it flips at least one of the opponent's disks.\n"
        "• To flip, your new disk and another of your disks must sandwich a line of\n"
        "  opponent disks horizontally, vertically, or diagonally with no gaps.\n"
        "• All sandwiched opponent disks in those directions flip to your color.\n"
        "• If a player has no valid moves, their turn is skipped.\n"
        "• The game ends when no player can move or the board is full.\n"
        "• The player with the most disks on the board wins.\n";

    QMessageBox::information(
        this,
        "Othello Rules",
        rulesText
        );
}

