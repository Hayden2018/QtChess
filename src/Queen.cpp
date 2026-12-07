#include "Queen.h"

Queen::Queen(Player player, int row, int col, ChessPiece* (*chessBoard)[8][8]) :
    ChessPiece (player, row, col, chessBoard)
{}

char Queen::getImage() const {
    switch (player) {
    case WHITE: return IMAGE_WHITE;
    case BLACK: return IMAGE_BLACK;
    }
    return '?';
}

void Queen::calculatePotentialMoves(bool potentialMoves[8][8]) {
    for(int i = 0; i < 8; ++i)
         for(int j = 0; j < 8; ++j)
             potentialMoves[i][j] = false;

    for(int i = 1; i < 8; ++i){
        if((row+i)<8) {
            if ((*chessBoard)[row+i][col] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row+i][col]))
                    potentialMoves[row+i][col] = true;
                break;
            }
            potentialMoves[row+i][col] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((row-i)>=0) {
            if ((*chessBoard)[row-i][col] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row-i][col]))
                    potentialMoves[row-i][col] = true;
                break;
            }
            potentialMoves[row-i][col] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((col+i)<8) {
            if ((*chessBoard)[row][col+i] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row][col+i]))
                    potentialMoves[row][col+i] = true;
                break;
            }
            potentialMoves[row][col+i] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((col-i)>=0) {
            if ((*chessBoard)[row][col-i] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row][col-i]))
                    potentialMoves[row][col-i] = true;
                break;
            }
            potentialMoves[row][col-i] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((row+i)<8 && (col+i)<8) {
            if ((*chessBoard)[row+i][col+i] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row+i][col+i]))
                    potentialMoves[row+i][col+i] = true;
                break;
            }
            potentialMoves[row+i][col+i] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((row+i)<8 && (col-i)>=0) {
            if ((*chessBoard)[row+i][col-i] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row+i][col-i]))
                    potentialMoves[row+i][col-i] = true;
                break;
            }
            potentialMoves[row+i][col-i] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((row-i)>=0 && (col+i)<8) {
            if ((*chessBoard)[row-i][col+i] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row-i][col+i]))
                    potentialMoves[row-i][col+i] = true;
                break;
            }
            potentialMoves[row-i][col+i] = true;
        }
        else break;
    }

    for(int i = 1; i < 8; ++i){
        if((row-i)>=0 && (col-i)>=0) {
            if ((*chessBoard)[row-i][col-i] != nullptr){
                if (isEnemyChessPiece((*chessBoard)[row-i][col-i]))
                    potentialMoves[row-i][col-i] = true;
                break;
            }
            potentialMoves[row-i][col-i] = true;
        }
        else break;
    }


}
