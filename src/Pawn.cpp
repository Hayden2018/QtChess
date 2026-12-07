#include "Pawn.h"
#include "Bishop.h"
#include "Rook.h"
#include "King.h"
#include "Knight.h"

Pawn::Pawn(Player player, int row, int col, ChessPiece* (*chessBoard)[8][8]) :
    ChessPiece (player, row, col, chessBoard),
    promotable(false),
    hasMoved(false),
    firstMoved(false),
    leftEnPassant(false),
    rightEnPassant(false),
    EnPassanted(false)
{}

char Pawn::getImage() const {
    switch (player) {
    case WHITE: return IMAGE_WHITE;
    case BLACK: return IMAGE_BLACK;
    }
    return '?';
}

void Pawn::calculatePotentialMoves(bool potentialMoves[8][8]) {
    for(int i = 0; i < 8; ++i)
         for(int j = 0; j < 8; ++j)
             potentialMoves[i][j] = false;

    int m;
    switch (player) {
    case BLACK: m = -1; break;
    case WHITE: m = 1; break;
    }

    if((*chessBoard)[row+m][col] == nullptr) potentialMoves[row+m][col] = true;
    bool eat_left = (col != 0) && ((*chessBoard)[row+m][col-1] != nullptr) && isEnemyChessPiece((*chessBoard)[row+m][col-1]);
    bool eat_right = (col != 7) && ((*chessBoard)[row+m][col+1] != nullptr) && isEnemyChessPiece((*chessBoard)[row+m][col+1]);
    bool can_jump = !hasMoved && ((*chessBoard)[row+m+m][col] == nullptr);
    rightEnPassant = (col != 7) && ((*chessBoard)[row][col+1] != nullptr)
                    && ((*chessBoard)[row][col+1]->getImage() == 'P' || (*chessBoard)[row][col+1]->getImage() == 'p')
                    && dynamic_cast<Pawn*>((*chessBoard)[row][col+1])->firstMoved;
    leftEnPassant = (col != 0) && ((*chessBoard)[row][col-1] != nullptr)
                     && ((*chessBoard)[row][col-1]->getImage() == 'P' || (*chessBoard)[row][col-1]->getImage() == 'p')
                     && dynamic_cast<Pawn*>((*chessBoard)[row][col-1])->firstMoved;

    if (eat_left) potentialMoves[row+m][col-1] = true;
    if (eat_right) potentialMoves[row+m][col+1] = true;
    if (can_jump) potentialMoves[row+m+m][col] = true;
    if (leftEnPassant) potentialMoves[row+m][col-1] = true;
    if (rightEnPassant) potentialMoves[row+m][col+1] = true;
}


ChessPiece* Pawn::move(int row, int col){

    ChessPiece* eaten;

    if(rightEnPassant){
        eaten = (*chessBoard)[this->row][this->col+1];
        (*chessBoard)[this->row][this->col+1] = nullptr;
        EnPassanted = true;

    }
    else if(leftEnPassant){
        eaten = (*chessBoard)[this->row][this->col-1];
        (*chessBoard)[this->row][this->col-1] = nullptr;
        EnPassanted = true;
    }
    else
        eaten = (*chessBoard)[row][col];

    (*chessBoard)[row][col] = this;
    (*chessBoard)[this->row][this->col] = nullptr;
    previousCol = this->col;
    previousRow = this->row;
    this->col = col;
    this->row = row;
    hasMoved = true;
    promotable = (row == 7 && player == WHITE) || (row == 0 && player == BLACK);
    int distance = this->row-previousRow;
    if(distance > 1 || distance < -1)
        firstMoved = true;

    rightEnPassant = false;
    leftEnPassant = false;
    return eaten;
}
