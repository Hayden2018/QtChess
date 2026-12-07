#include "King.h"

King::King(Player player, int row, int col, ChessPiece* (*chessBoard)[8][8]) :
    ChessPiece (player, row, col, chessBoard),
    check(false),
    hasMoved(false),
    castledKingSide(false),
    castledQueenSide(false)
{}

char King::getImage() const {
    switch (player) {
    case WHITE: return IMAGE_WHITE;
    case BLACK: return IMAGE_BLACK;
    }
    return '?';
}

void King::calculatePotentialMoves(bool potentialMoves[8][8]) {

    for(int i = 0; i < 8; ++i)
         for(int j = 0; j < 8; ++j)
             potentialMoves[i][j] = false;

    bool valid_row, valid_col;
    for(int i = row-1; i < row+2; ++i)
        for(int j = col-1; j < col+2; ++j){
            valid_row = (i > -1) && (i < 8);
            valid_col = (j > -1) && (j < 8);
            if(!valid_row || !valid_col) continue;
            if((*chessBoard)[i][j] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[i][j]))
                    potentialMoves[i][j] = true;
                else continue;
            }
            else potentialMoves[i][j] = true;
        }

    if(canCastleGivenSide(KING_SIDE)) potentialMoves[row][col+2] = true;
    if(canCastleGivenSide(QUEEN_SIDE)) potentialMoves[row][col-2] = true;

}

bool King::calculatePotentialCheck() const {

    bool danger = false;
    bool capture_grid[8][8];
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j){
            ChessPiece* c = (*chessBoard)[i][j];
            if(c == nullptr || !isEnemyChessPiece(c)) continue;
            c->calculatePotentialCaptures(capture_grid);
            if(capture_grid[row][col]) danger = true;
        }
    return danger;

}

void King::updateCheck(){
    check = calculatePotentialCheck();
}

bool King::isCheck() const {
    return check;
}

ChessPiece* King::move(int row, int col){

    hasMoved = true;
    if(this->col + 2 == col){
        (*chessBoard)[row][7]->move(row, col-1);
        castledKingSide = true;
    } else if (this->col - 2 == col){
        (*chessBoard)[row][0]->move(row, col+1);
        castledQueenSide = true;
    }
    return ChessPiece::move(row, col);

}

bool King::canCastleGivenSide(CastlingSide castlingSide) const{

    if(hasMoved) return false;

    char rook;
    switch (player) {
    case WHITE: rook = 'R'; break;
    case BLACK: rook = 'r'; break;
    }

    bool queen_side_empty = true;
    bool king_side_empty = true;
    for(int i = 1; i < 4; ++i)
        if((*chessBoard)[row][col-i] != nullptr){
            queen_side_empty = false;
            break;
        }
    for(int i = 1; i < 3; ++i)
        if((*chessBoard)[row][col+i] != nullptr){
            king_side_empty = false;
            break;
        }

    bool can_castle_king = king_side_empty
                           && (*chessBoard)[row][col+3] != nullptr
                           && (*chessBoard)[row][col+3]->getImage() == rook
                           && (*chessBoard)[row][col+3]->canCastle();

    bool can_castle_queen = queen_side_empty
                            && (*chessBoard)[row][col-4] != nullptr
                            && (*chessBoard)[row][col-4]->getImage() == rook
                            && (*chessBoard)[row][col-4]->canCastle();

    switch (castlingSide) {
    case KING_SIDE: return can_castle_king;
    case QUEEN_SIDE: return can_castle_queen;
    }
    return false;
}

bool King::hasCastled() const{
    return (castledKingSide || castledQueenSide);
}




