#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>

#include "othelloscene.h"
#include "othellogame.h"
#include "leaderboardmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    //called when player clicks on a board tile
    void handleTileClicked(int row, int col);

    //called by player turn timer
    void handleTurnTimeout();

    //leaderboard button
    void on_leaderboardButton_clicked();

    //pause-resume game button
    void on_pauseButton_clicked();

    //quit button
    void on_quitButton_clicked();

private:
    Ui::MainWindow *ui;

    //game logic
    othelloscene* scene_;
    othellogame game_;

    //timer
    QTimer *turn_timer_;
    int remaining_seconds_;

    //pause on or off
    bool is_paused_ = false;

    //players names
    QString player1_name_;
    QString player2_name_;

    //are clicks allowed right now?
    bool input_enabled_;

    //heloper functions
    void setupBoard();
    void startNewGame();
    void startTurnTimer();
    void resetTurnTimer();
    void updateTimerDebug();
    void updateBoardFromGame();
    void updateStatusDebug(const QString &msg);

    //game over pop up
    void showGameOverDialog(int black_count, int white_count);
    //leaderboard and csv
    LeaderboardManager leaderboard_{"leaderboard.csv"};
    //leaderboard helper:
    void recordGameOverToLeaderboard(int black_count, int white_count);


};
#endif // MAINWINDOW_H
