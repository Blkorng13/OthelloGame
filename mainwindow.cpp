#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDebug>
#include <QPainter>
#include "othellotile.h"
#include "startgamedialog.h"
#include <QMessageBox>
#include "leaderboarddialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , scene_(nullptr)
    , turn_timer_(nullptr)
    , remaining_seconds_(0)
    , input_enabled_(true)
{
    ui->setupUi(this);

    //start leaderboard
    leaderboard_.loadFromFile();

    //pause set up -> default is pause
    is_paused_=false;
    if (ui->pauseButton) {ui->pauseButton->setText("Pause");}

    connect(ui->newGameButton, &QPushButton::clicked, this, &MainWindow::startNewGame);

    //1. create scene and link to QGraphicsview
    scene_ = new othelloscene(this);
    ui->boardView->setScene(scene_);
    setupBoard();

    //2. connect tile clicks to the slot
    connect(scene_, &othelloscene::tileClicked, this, &MainWindow::handleTileClicked);

    //3. start the turn time-> updates every second
    turn_timer_ =  new QTimer(this);
    connect(turn_timer_, &QTimer::timeout, this, &MainWindow::handleTurnTimeout);
    //4. Start a new game
    startNewGame();



}

MainWindow::~MainWindow()
{
    delete ui;
}

//build a board in the viewer and set the defaults
void MainWindow::setupBoard() {

    const int rows = 8;
    const int cols = 8;
    const int tileSize = 60;

    scene_->initializeBoard(rows, cols, tileSize);

    ui->boardView->setRenderHint(QPainter::Antialiasing); //smoothes edges
    ui->boardView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); //no scroll
    ui->boardView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); //no scroll
    // ui->boardView->fitInView(scene_->sceneRect(), Qt::KeepAspectRatio); //fit scene so it keeps aspect ratio




}

//reset for a new game
void MainWindow::startNewGame() {

    //dialog box for starting the game
    StartGameDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) {updateStatusDebug("New game cancelled");
        return;}

    //get names use defaults if empty
    player1_name_=dlg.player1Name();
    player2_name_=dlg.player2Name();
    if (player1_name_.isEmpty()) player1_name_ = "Black";
    if (player2_name_.isEmpty()) player2_name_ = "White";



    //settings at start of a new game
    game_.reset_board();
    updateBoardFromGame();

    //pause settings
    is_paused_=false;
    if (ui->pauseButton) {ui->pauseButton->setText("Pause");}


    QString msg = QString("New game: %1 (Black) vs %2 (White). %1 to move.").arg(player1_name_).arg(player2_name_);

    updateStatusDebug("New game started");

    input_enabled_ = true;
    resetTurnTimer();
    startTurnTimer();
}
void MainWindow::resetTurnTimer()
{
    remaining_seconds_=30;
    updateTimerDebug();
}



//start or restart timer
void MainWindow::startTurnTimer() {

    turn_timer_->start(1000); //this is in millisec
}

//update each timer tic (every sec)
void MainWindow::handleTurnTimeout() {
    --remaining_seconds_;
    if (remaining_seconds_ > 0) {updateTimerDebug();
        return;}

    //time runs out end turn
    turn_timer_->stop();

    DiskColor current = game_.current_player();
    QString skipped = (current == DiskColor::Black) ? "Black" : "White";
    updateStatusDebug(skipped + " ran out of time. Turn skipped.");

    //switch to opponenet
    game_.switch_player();

    //if game is over after switch -> stop game
    if (game_.is_game_over()) {
        int black_count, white_count;
        game_.count_scores(black_count, white_count);
        updateBoardFromGame();
        // QString result = QString("Game over. Black: %1, White %2").arg(black_count).arg(white_count);
        // updateStatusDebug(result);

        //do leaderboard
        recordGameOverToLeaderboard(black_count, white_count);

        showGameOverDialog(black_count, white_count);
        return;
        }
    //else start the next players turn
        resetTurnTimer();
        startTurnTimer();

}

//when a player clicks a tile:
void MainWindow::handleTileClicked(int row, int col) {

    //if in the middle of a move /animation->ignore clicks
    if (!input_enabled_) {
        updateStatusDebug("Please wait for the current move to finish.");
        return;
    }

    //pause status changes
    if (is_paused_) { updateStatusDebug("Game paused -> Press resume to play");
        return;}
    if (game_.is_game_over()) { updateStatusDebug("The game is over");
        return;}

    //temp disabled click while the move is processed
    input_enabled_ = false;

    //if game is over -> ignore
    if (game_.is_game_over()) {updateStatusDebug("The game is over.");
        input_enabled_ = true;
        return;
        }
    //chick is the click is a valid move
    if (!game_.is_valid_move(row, col)) {
        updateStatusDebug(QString("Invalid move. Try another tile."));
        input_enabled_ = true;
        return;
    }

    //apply the players move -> add a disk and flip all appropriate tiles
    if (!game_.apply_move(row, col)) { updateStatusDebug("ERROR: Move failed.");
        input_enabled_ = true;
        return;}

    //change the board to reflect
    updateBoardFromGame();

    //check if game is over
    if (game_.is_game_over()) {
        turn_timer_->stop();

        int black_count, white_count;
        game_.count_scores(black_count, white_count);

        QString result = QString("Game over! Black: %1, White: %2").arg(black_count).arg(white_count);
        updateBoardFromGame(); //just to be safe

        recordGameOverToLeaderboard(black_count, white_count);
        showGameOverDialog(black_count, white_count);
        return;
    }

    //else switch
    game_.switch_player();
    //make sure there are moves
    if (!game_.has_any_valid_move(game_.current_player())) {
        //skip back to other player
        game_.switch_player();

        //if THIS player also has no moves → game over
        if (!game_.has_any_valid_move(game_.current_player())) {
            //now game over
        }
    }
    resetTurnTimer();
    startTurnTimer();
    DiskColor current = game_.current_player();
    QString who = (current == DiskColor::Black) ? "Black" : "White";
    updateStatusDebug(who + "'s turn");
    input_enabled_ = true;



}

//redraw all tiles based on the state of board
void MainWindow::updateBoardFromGame()
{
    // We just iterate all items in the scene and update OthelloTile objects
    const auto itemsList = scene_->items();
    for (QGraphicsItem *item : itemsList) {
        auto *tile = dynamic_cast<OthelloTile *>(item);
        if (!tile) continue;

        int r = tile->row();
        int c = tile->col();
        DiskColor color = game_.tile_at(r, c);
        tile->setDiskColor(color);
    }
}

//show the timer using qDebug
void MainWindow::updateTimerDebug()
{
    DiskColor current = game_.current_player();
    QString who = (current == DiskColor::Black) ? "Black" : "White";

    QString text = QString("%1: %2 seconds remaining").arg(who).arg(remaining_seconds_);

    //update the label ui so players can see countdwon
    // ui->timerLabel->setText(text);

    //change color when only 10 sec left
    //update label ui so players can see countdown
    if (ui->timerLabel) {ui->timerLabel->setText(text);
        //time remaining change color
        if (remaining_seconds_<=10){
            ui->timerLabel->setStyleSheet("QLabel { " " color:red; " "font-weight: bold; " "}" );
        }
        else {
            ui->timerLabel->setStyleSheet("QLabel { " " color:black; " "font-weight: bold; " "}" );
        }

        }


}




//simple debug status helper
void MainWindow::updateStatusDebug(const QString &msg)
{
    qDebug() << "[STATUS]" << msg;
    //update evertime updatestatus called
    if (ui->turnLabel) {ui->turnLabel->setText(msg);}
}

void MainWindow::showGameOverDialog(int black_count, int white_count)
{
    QString resultText;

    if (black_count>white_count) {
        resultText = QString("Game over!\nBlack wins.\nBlack: %1  White: %2").arg(black_count).arg(white_count);}
    else if (white_count> black_count) {
        resultText = QString("Game over!\nWhite wins.\nBlack: %1  White: %2").arg(black_count).arg(white_count);}
    else {
        resultText = QString("Game over!\nIt’s a draw.\nBlack: %1  White: %2").arg(black_count).arg(white_count);
        }

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Game Over");
    msgBox.setText(resultText);
    msgBox.setIcon(QMessageBox::Information);

    //Add "New Game" & "Quit" buttons
    QPushButton *newGameButton = msgBox.addButton("New Game", QMessageBox::AcceptRole);
    QPushButton *quitButton= msgBox.addButton("Quit", QMessageBox::RejectRole);

    msgBox.exec();

    if (msgBox.clickedButton() == newGameButton) {
        startNewGame();} //reset board + timer + status
    else if (msgBox.clickedButton() == quitButton) {
        close();}//close the main window / app

}

//record stats for leaderboard
void MainWindow::recordGameOverToLeaderboard(int black_count, int white_count) {
    //player1 is black and player 2 is white
    int winner = 0; //0 is draw, 1 is player 1, 2 is player 2

    if (black_count > white_count) {winner = 1;}
    else if (white_count> black_count) {winner=2;}

    leaderboard_.recordGameResult(player1_name_, player2_name_, winner);
    leaderboard_.saveToFile();




}

//leader  board button slot imp
void MainWindow::on_leaderboardButton_clicked() {
    //get current top players lb manager
    QVector<PlayerStats> top = leaderboard_.topPlayers(10);

    LeaderboardDialog dlg(this);
    dlg.setPlayers(top);
    dlg.exec();
}

//pause button implementation
void MainWindow::on_pauseButton_clicked() {
    //ignore if game over
    if (game_.is_game_over()) {updateStatusDebug("Game over -> No Pause");
        return;}

    //change paused state
    DiskColor current = game_.current_player();
    QString who = (current == DiskColor::Black) ? "Black" : "White";
    //base on timer -> solves status problem
    if (turn_timer_->isActive()) {
        //we are PAUSING
        turn_timer_->stop();
        updateStatusDebug(who + "'s turn paused.");
        ui->pauseButton->setText("Resume");
    } else {
        //we are RESUMING
        startTurnTimer();
        updateStatusDebug(who + "'s turn resumed.");
        ui->pauseButton->setText("Pause");
    }


}

void MainWindow::on_quitButton_clicked() {
    //stop timer
    if (turn_timer_->isActive()) {turn_timer_->stop();}

    //Count final scores
    int black_count, white_count;
    game_.count_scores(black_count, white_count);

    QString msg = QString("Game quit early -> Scores not saved");

    QMessageBox::information(this, "Game Over", msg);


    //reset game state
    startNewGame();


}








