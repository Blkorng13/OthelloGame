#include "othellogame.h"







othellogame::othellogame() {



    reset_board();

}

void othellogame::reset_board() {

    //board starts empty -> pregame
    for (int r=0; r<BOARD_SIZE; ++r) {
        for (int c=0; c<BOARD_SIZE; ++c) {
            board_[r][c] = DiskColor::None;
        }}
    //board at game start -> center 4
    board_[3][3] = DiskColor::White;
    board_[3][4] = DiskColor::Black;
    board_[4][3] = DiskColor::Black;
    board_[4][4] = DiskColor::White;

    //start of game -> black ALWAYs goes first
    current_player_ = DiskColor::Black;

    }

bool othellogame::in_bounds(int row, int col) const {
        return row>=0 && row < BOARD_SIZE && col >=0 && col < BOARD_SIZE;

    }

void othellogame::switch_player() {
    if (current_player_==DiskColor::Black) {current_player_=DiskColor::White;}
    else if (current_player_==DiskColor::White) {current_player_=DiskColor::Black;}
    //current player::None shouldnt happen
}

DiskColor othellogame::tile_at(int row, int col) const {
    if (!in_bounds(row, col)) {return DiskColor::None;}
    return board_[row][col];


}

//moves and flipping code
//1. target tile must be empty
//2. at least 1 of 8 directions you have: 1 enemy disk and own disk with no space
//in other words you HAVE to capture
int othellogame::count_flips_in_direction (int row, int col, int drow, int dcol, DiskColor player) const {
    int r = row+drow;
    int c = col+dcol;
    int count=0;

    //get enemy color
    DiskColor opponent = (player==DiskColor::Black) ? DiskColor::White : DiskColor::Black;
    //there must be an enemy disk
    if (!in_bounds(r,c) || board_[r][c] != opponent) {return 0;}

    //count enemy disks
    while(in_bounds(r,c) && board_[r][c] == opponent) {
        ++count;
        r+=drow;
        c+=dcol;
    }

    //reach play disk
    if (!in_bounds(r,c) || board_[r][c] != player) {return 0;}

    return count;
}

bool othellogame::is_valid_move(int row, int col) const {
    //must be on the board and have no disk
    if (!in_bounds(row, col) || board_[row][col] != DiskColor::None) {return false;}

    DiskColor player = current_player_;

    //check every direction
    const int directions[8][2] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        { 0, -1},          { 0, 1},
        { 1, -1}, { 1, 0}, { 1, 1}
    };

    for (auto &dir : directions) { //all comditions met
        int drow=dir[0];
        int dcol=dir[1];

        int flips = count_flips_in_direction(row, col, drow, dcol, player);
        if (flips > 0) {return true;}
    }
    return false; //not valid
}

void othellogame::flip_in_direction(int row, int col, int drow, int dcol, DiskColor player) {

    int flips = count_flips_in_direction(row, col, drow, dcol, player);
    if (flips <=0) {return;}

    int r = row+drow;
    int c = col + dcol;

    for (int i =0; i<flips; ++i) {
        board_[r][c] = player;
        r += drow;
        c += dcol;

    }

}

bool othellogame::apply_move(int row, int col) {
    if (!is_valid_move(row, col)) {return false;}

    DiskColor player = current_player_;

    //put the new disk down
    board_[row][col] = player;

    //flip every way
    //check every direction
    const int directions[8][2] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        { 0, -1},          { 0, 1},
        { 1, -1}, { 1, 0}, { 1, 1}
    };

    for (auto &dir : directions) {flip_in_direction(row, col, dir[0],dir[1], player);}

    return true;


}

bool othellogame::has_any_valid_move(DiskColor player) const {

    DiskColor original = current_player_;

    const_cast<othellogame*>(this)->current_player_ = player;

    bool found = false;
    for (int r=0; r<BOARD_SIZE && !found; ++r) {
        for (int c=0; c< BOARD_SIZE && !found; ++c){
            if (is_valid_move(r,c)) {found=true;}

        }
    }
    const_cast<othellogame*>(this)->current_player_ = original;
    return found;
}

bool othellogame::is_game_over() const {

    bool black_has = has_any_valid_move(DiskColor::Black);
    bool white_has = has_any_valid_move(DiskColor::White);
    return !black_has && !white_has;
}

void othellogame::count_scores(int &black_count, int &white_count) const {

    black_count=0;
    white_count=0;

    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            if (board_[r][c] == DiskColor::Black) {
                ++black_count;
            } else if (board_[r][c] == DiskColor::White) {
                ++white_count;
            }
        }
    }

}





