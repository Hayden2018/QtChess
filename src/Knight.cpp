#include "Knight.h"

Knight::Knight(Player player, int row, int col, ChessPiece* (*chessBoard)[8][8]):
    ChessPiece::ChessPiece(player, row, col, chessBoard)
{}

char Knight::getImage() const {
    switch (player) {
    case WHITE: return IMAGE_WHITE;
    case BLACK: return IMAGE_BLACK;
    }
    return '?';
}

void Knight::calculatePotentialMoves(bool potentialMoves[8][8]) {
    for(int i = 0; i < 8; ++i)
         for(int j = 0; j < 8; ++j)
             potentialMoves[i][j] = false;

    int row_pos[8] = {2, 1, -1, -2, -2, -1, 1, 2};
    int col_pas[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    int i, j;
    for(int k = 0; k < 8; ++k){
        i = row_pos[k];
        j = col_pas[k];
        if((row+i)<8 && (col+j)<8 && (row+i)>-1 && (col+j)>-1){
            if((*chessBoard)[row+i][col+j] != nullptr && isEnemyChessPiece((*chessBoard)[row+i][col+j]))
                potentialMoves[row+i][col+j] = true;
            else if((*chessBoard)[row+i][col+j] == nullptr)
                potentialMoves[row+i][col+j] = true;
        }
    }

}
