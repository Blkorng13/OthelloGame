#ifndef LEADERBOARDDIALOG_H
#define LEADERBOARDDIALOG_H

#include <QDialog>
#include <QVector>
#include "leaderboardmanager.h"

namespace Ui {
class LeaderboardDialog;
}

class LeaderboardDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LeaderboardDialog(QWidget *parent = nullptr);
    ~LeaderboardDialog();

    //put player stats in table
    void setPlayers(const QVector<PlayerStats> &players);

private:
    Ui::LeaderboardDialog *ui;
};

#endif // LEADERBOARDDIALOG_H
