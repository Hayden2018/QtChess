#include "ChessPiece.h"

ChessPiece::ChessPiece(Player player, int row, int col, ChessPiece* (*chessBoard)[8][8]):
    player(player),
    row(row),
    col(col),
    previousRow(row),
    previousCol(col),
    potentialCapturedChessPiece(nullptr),
    chessBoard(chessBoard)
{}


int ChessPiece::getRow() const {
    return row;
}

int ChessPiece::getCol() const {
    return col;
}

bool ChessPiece::isEnemyChessPiece(ChessPiece* chessPiece) const {
    return chessPiece->player != player;
}

ChessPiece* ChessPiece::move(int row, int col){
    ChessPiece* eaten = (*chessBoard)[row][col];
    (*chessBoard)[row][col] = this;
    (*chessBoard)[this->row][this->col] = nullptr;
    previousCol = this->col;
    previousRow = this->row;
    this->col = col;
    this->row = row;
    return eaten;
}

void ChessPiece::calculatePotentialCaptures(bool potentialCaptures[8][8]) {
    bool potentialMoves[8][8];
    calculatePotentialMoves(potentialMoves);
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            potentialCaptures[i][j] = false;

    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            if(potentialMoves[i][j] && (*chessBoard)[i][j] && isEnemyChessPiece((*chessBoard)[i][j]))
                potentialCaptures[i][j] = true;

}

void ChessPiece::potentialMove(int row, int col){
    potentialCapturedChessPiece = (*chessBoard)[row][col];
    (*chessBoard)[row][col] = this;
    (*chessBoard)[this->row][this->col] = nullptr;
    previousCol = this->col;
    previousRow = this->row;
    this->col = col;
    this->row = row;
}

void ChessPiece::undoPotentialMove(){
    (*chessBoard)[previousRow][previousCol] = this;
    (*chessBoard)[row][col] = potentialCapturedChessPiece;
    potentialCapturedChessPiece = nullptr;
    col = previousCol;
    row = previousRow;
}

bool ChessPiece::canCastle() const {
    return false;
}


