#include "leaderboarddialog.h"
#include "ui_leaderboarddialog.h"
#include <QHeaderView>
#include <QTableWidgetItem>




LeaderboardDialog::LeaderboardDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LeaderboardDialog)
{
    ui->setupUi(this);

    //set table columns
    ui->tableWidget->setColumnCount(4);
    //table headers
    QStringList headers;
    headers << "Player" << "Games Played" << "Games Won" << "Win %";
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

}


LeaderboardDialog::~LeaderboardDialog()
{
    delete ui;
}

void LeaderboardDialog::setPlayers(const QVector<PlayerStats> &players) {
    ui->tableWidget->setRowCount(players.size());
    for (int row = 0; row < players.size(); ++row) {
        const PlayerStats &ps = players[row];

        auto *nameItem = new QTableWidgetItem(ps.name);
        auto *playedItem = new QTableWidgetItem(QString::number(ps.gamesPlayed));
        auto *wonItem= new QTableWidgetItem(QString::number(ps.gamesWon));
        auto *pctItem = new QTableWidgetItem(QString::number(ps.winPercentage(), 'f', 1));  // 1 decimal place


        ui->tableWidget->setItem(row, 0, nameItem);
        ui->tableWidget->setItem(row, 1, playedItem);
        ui->tableWidget->setItem(row, 2, wonItem);
        ui->tableWidget->setItem(row, 3, pctItem);
    }
}



















