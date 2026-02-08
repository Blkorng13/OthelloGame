#ifndef OTHELLOGAME_H
#define OTHELLOGAME_H

#include "diskcolor.h"

class othellogame
{
public:
    static const int BOARD_SIZE =8;
    //construct
    othellogame();

    //reset board
    void reset_board();

    //getter for player turn
    DiskColor current_player() const {return current_player_;}
    //change player for next move
    void switch_player();
    //check for valid move

    //read the tile -> black, white or none
    DiskColor tile_at(int row, int col) const;

    bool is_valid_move(int row, int col) const;

    //apply the players move choice return false if not completed
    bool apply_move(int row, int col);
    //check if player HAS a move available
    bool has_any_valid_move(DiskColor player) const;

    //game over -> T/F
    bool is_game_over() const;

    //count the disks for ENDGAME
    void count_scores(int &black_count, int &white_count) const;

private:
    DiskColor board_[BOARD_SIZE][BOARD_SIZE];
    DiskColor current_player_;

    //helpers:
    //helper for valid move -> is row/col in bounds
    bool in_bounds(int row, int col) const;
    //count disks to flip for score
    int count_flips_in_direction(int row, int col, int drow, int dcol, DiskColor player) const;


    //FLIP action
    void flip_in_direction(int row, int col, int drow, int dcol, DiskColor player);







};

#endif // OTHELLOGAME_H
