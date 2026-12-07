#include "ChessGame.h"
#include "promotiondialog.h"
#include <string>

/******************************
 * Constructor and Destructor *
 ******************************/

ChessGame::ChessGame():
    pawnFirstMove(nullptr),
    selectedChessPiece(nullptr),
    currentPlayer(WHITE),
    end(false)
{
    game_window = new GameWindow(nullptr, this);
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            chessBoard[i][j] = nullptr;
    whiteKing = new King(WHITE, 0, 4, &chessBoard);
    blackKing = new King(BLACK, 7, 4, &chessBoard);
    chessBoard[0][4] = whiteKing;
    chessBoard[7][4] = blackKing;
    chessBoard[7][3] = new Queen(BLACK, 7, 3, &chessBoard);
    chessBoard[0][3] = new Queen(WHITE, 0, 3, &chessBoard);
    chessBoard[7][0] = new Rook(BLACK, 7, 0, &chessBoard);
    chessBoard[7][7] = new Rook(BLACK, 7, 7, &chessBoard);
    chessBoard[0][0] = new Rook(WHITE, 0, 0, &chessBoard);
    chessBoard[0][7] = new Rook(WHITE, 0, 7, &chessBoard);
    chessBoard[7][1] = new Knight(BLACK, 7, 1, &chessBoard);
    chessBoard[7][6] = new Knight(BLACK, 7, 6, &chessBoard);
    chessBoard[0][1] = new Knight(WHITE, 0, 1, &chessBoard);
    chessBoard[0][6] = new Knight(WHITE, 0, 6, &chessBoard);
    chessBoard[7][2] = new Bishop(BLACK, 7, 2, &chessBoard);
    chessBoard[7][5] = new Bishop(BLACK, 7, 5, &chessBoard);
    chessBoard[0][2] = new Bishop(WHITE, 0, 2, &chessBoard);
    chessBoard[0][5] = new Bishop(WHITE, 0, 5, &chessBoard);
    for(int i = 0; i < 8; ++i){
        chessBoard[6][i] = new Pawn(BLACK, 6, i, &chessBoard);
        chessBoard[1][i] = new Pawn(WHITE, 1, i, &chessBoard);
    }

    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            if(chessBoard[i][j] != nullptr) game_window->set_piece(i, j, chessBoard[i][j]->getImage());

    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j){
            Square* s = game_window->get_square(i,j);
            connect(s, &Square::clicked_with_pos, this, &ChessGame::processUserInput);
        }

}

ChessGame::~ChessGame() {
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            if(chessBoard[i][j] != nullptr) delete chessBoard[i][j];
}



/********************
 * ChessBoard State *
 ********************/

King* ChessGame::getPlayerKing(Player player) const {
    switch (player) {
    case(WHITE):return whiteKing;
    case(BLACK):return blackKing;
    }
    return nullptr;
}

bool ChessGame::hasValidMoves(Player player) const {
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j){
            if(chessBoard[i][j] == nullptr || chessBoard[i][j]->player != player) continue;
            else {
                bool valid_moves[8][8];
                calculateValidMoves(chessBoard[i][j], valid_moves);
                for(int k = 0; k < 8; ++k)
                    for(int l = 0; l < 8; ++l)
                        if(valid_moves[k][l]) return true;
            }
        }
    return false;
}

void ChessGame::calculateValidMoves(ChessPiece* chessPiece, bool validMoves[8][8]) const {

    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            validMoves[i][j] = false;
    if(chessPiece == nullptr) return;

    bool potentialMoves[8][8];
    chessPiece->calculatePotentialMoves(potentialMoves);

    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            if(potentialMoves[i][j]){
                chessPiece->potentialMove(i, j);
                bool check;
                switch(chessPiece->player){
                case BLACK:
                    blackKing->updateCheck();
                    check = blackKing->isCheck();
                    break;
                case WHITE:
                    whiteKing->updateCheck();
                    check = whiteKing->isCheck();
                    break;
                }
                if (!check) validMoves[i][j] = true;
                chessPiece->undoPotentialMove();
            }

    blackKing->updateCheck();
    whiteKing->updateCheck();
}

ChessPiece* ChessGame::promotePawn(Pawn* pawn) {
     char choice = get_game_window()->get_promotion_choice(pawn->player);
     int row = pawn->row;
     int col = pawn->col;
     Player p = pawn->player;
     delete pawn;
     switch(choice){
     case 'Q':
         chessBoard[row][col] = new Queen(p, row, col, &chessBoard);
         break;
     case 'R':
         chessBoard[row][col] = new Rook(p, row, col, &chessBoard);
         break;
     case 'N':
         chessBoard[row][col] = new Knight(p, row, col, &chessBoard);
         break;
     case 'B':
         chessBoard[row][col] = new Bishop(p, row, col, &chessBoard);
         break;
     }
     return chessBoard[row][col];
}



/******************
 * ChessGame Flow *
 ******************/

void ChessGame::processUserInput(int row, int col) {

    if(end) return;

    if(selectedChessPiece == nullptr){
        game_window->reset_highlighted();
        displayCurrentPlayerCheck();
        selectChessPiece(row, col);
        if(selectedChessPiece != nullptr)
            displaySelectedChessPieceValidMoves();
        else
            game_window->set_highlighted(row, col, true);
    }
    else if(selectedChessPiece->player != currentPlayer){
        game_window->reset_highlighted();
        displayCurrentPlayerCheck();
        selectedChessPiece = nullptr;
        processUserInput(row, col);
    }
    else {
        bool valid_moves[8][8];
        calculateValidMoves(selectedChessPiece, valid_moves);
        if(valid_moves[row][col]){
            game_window->set_piece(selectedChessPiece->row, selectedChessPiece->col, ' ');
            ChessPiece* temp = selectedChessPiece->move(row, col);

            if(temp) delete temp;
            char type = selectedChessPiece->getImage();
            if(type == 'P' || type == 'p'){
                Pawn* p = dynamic_cast<Pawn*>(selectedChessPiece);
                if(p->EnPassanted && p->player == BLACK)
                    game_window->set_piece(p->row+1, selectedChessPiece->col, ' ');
                if(p->EnPassanted && p->player == WHITE)
                    game_window->set_piece(p->row-1, selectedChessPiece->col, ' ');
                if(p->promotable)
                    selectedChessPiece = promotePawn(p);
            }
            if(type == 'K' || type == 'k'){
                King* k = dynamic_cast<King*>(selectedChessPiece);
                if(k->hasCastled()){
                    if(k->castledKingSide){
                        game_window->set_piece(k->row, 7, ' ');
                        game_window->set_piece(k->row, 5, char(type+('r'-'k')));
                        k->castledKingSide = false;
                    }
                    else{
                        game_window->set_piece(k->row, 0, ' ');
                        game_window->set_piece(k->row, 3, char(type+('r'-'k')));
                        k->castledQueenSide = false;
                    }
                }
            }
            game_window->set_piece(row, col, selectedChessPiece->getImage());
            selectedChessPiece = nullptr;
            nextPlayerTurn();
        }
        else {
            game_window->reset_highlighted();
            displayCurrentPlayerCheck();
            selectedChessPiece = nullptr;
            processUserInput(row, col);
        }
    }
}


void ChessGame::selectChessPiece(int row, int col) { selectedChessPiece = chessBoard[row][col];}
//void ChessGame::moveSelectedChessPiece(int row, int col) { selectedChessPiece->move(row, col);}
void ChessGame::nextPlayerTurn() {
    selectedChessPiece = nullptr;
    if(currentPlayer == BLACK) currentPlayer = WHITE;
    else currentPlayer = BLACK;
    game_window->set_current_player(currentPlayer);
    game_window->reset_highlighted();
    displayCurrentPlayerCheck();
    King* currentKing;
    switch(currentPlayer){
    case WHITE: currentKing = whiteKing; break;
    case BLACK: currentKing = blackKing; break;
    }
    if(!hasValidMoves(currentPlayer)){
        end = true;
        if(currentKing->isCheck())
            game_window->show_checkmate_label();
        else
            game_window->show_stalemate_label();
    }

    char pawn;
    switch(currentPlayer){
    case WHITE: pawn = 'P'; break;
    case BLACK: pawn = 'p'; break;
    }

    for(int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            if(chessBoard[i][j] != nullptr && chessBoard[i][j]->getImage() == pawn){
                Pawn* p = dynamic_cast<Pawn*>(chessBoard[i][j]);
                p->firstMoved = false;
                p->EnPassanted = false;
            }

}



/**************
 * Graphic UI *
 **************/

GameWindow* ChessGame::get_game_window() const {
    return game_window;
}
void ChessGame::startGraphicUI() {
    game_window->show();
}
void ChessGame::displaySelectedChessPieceValidMoves() const {

    bool valid_moves[8][8];
    calculateValidMoves(selectedChessPiece, valid_moves);
    std::string color;
    if(selectedChessPiece->player == currentPlayer)
        color = "green";
    else
        color = "purple";

    game_window->set_highlighted(selectedChessPiece->row, selectedChessPiece->col, true, color);
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 8; ++j)
            if(valid_moves[i][j])
                game_window->set_highlighted(i, j, true, color);

}

void ChessGame::displayCurrentPlayerCheck() const {
    King* currentKing;
    switch(currentPlayer){
    case WHITE: currentKing = whiteKing; break;
    case BLACK: currentKing = blackKing; break;
    }
    currentKing->updateCheck();
    if(currentKing->isCheck())
        game_window->set_highlighted(currentKing->row, currentKing->col, true, "red");
}

//void ChessGame::updateCastlingGUI() const {}



/**************
 * Console UI *
 **************/

void ChessGame::startConsoleUI() {
    do {
        displayChessBoardConsole();
        cout << ((currentPlayer == WHITE)? "White" : "Black") << "'s Turn." << endl;

        int row, col;
        char confirm;
        do {
            do {
                do {
                    cout << "Select your Chess Piece (col, row): ";
                    cin >> col >> row; col -= 1; row -=1;
                    if ((row < 0) || (row >= 8) || (col < 0) || (col >= 8)) continue;

                    if ((chessBoard[row][col] != nullptr) && (chessBoard[row][col]->player != currentPlayer)) {
                        selectedChessPiece = nullptr;
                    }
                    else {
                        selectedChessPiece = chessBoard[row][col];
                    }
                    calculateValidMoves(selectedChessPiece, selectedChessPieceValidMoves);
                } while (selectedChessPiece == nullptr);
                cout << endl;
                displaySelectedChessPieceValidMovesConsole();

                cout << "Confirm selection? (Y/N) ";
                cin >> confirm;
            } while ((confirm != 'Y') && (confirm != 'y'));

            cout << "Make your Move (col, row): ";
            cin >> col >> row; col -= 1; row -=1;
            cout << endl;
        } while ((row < 0) || (row >= 8) || (col < 0) || (col >= 8) || !selectedChessPieceValidMoves[row][col]);
        ChessPiece* occupyingChessPiece = selectedChessPiece->move(row, col);
        delete occupyingChessPiece;

        selectedChessPiece = nullptr;
        fill_n(&selectedChessPieceValidMoves[0][0], 64, false); // Reset all to false.
        currentPlayer = ((currentPlayer == WHITE)? BLACK : WHITE);
        getPlayerKing(currentPlayer)->updateCheck();
    } while (hasValidMoves(currentPlayer));

    displayChessBoardConsole();
    if (getPlayerKing(currentPlayer)->isCheck()) {
        cout << ((currentPlayer == WHITE)? "White" : "Black") << " Checkmate! " << ((currentPlayer == WHITE)? "Black" : "White") << " wins!" << endl;
    }
    else {
        cout << "Stalemate!" << endl;
    }
}

void ChessGame::displayChessBoardConsole() const {
    cout << " |---|---|---|---|---|---|---|---|\n";
    for (int row = 7; row >= 0; row--) {
        cout << row + 1;
        for (int col = 0; col < 8; col++) {
            cout << "|";

            if (chessBoard[row][col] == nullptr) {
                cout << "   ";
            }
            else {
                if ((chessBoard[row][col] == getPlayerKing(currentPlayer)) && getPlayerKing(currentPlayer)->isCheck()) {
                    cout << "!" << chessBoard[row][col]->getImage() << "!";
                }
                else {
                    cout << " " << chessBoard[row][col]->getImage() << " ";
                }
            }
        }
        cout << "|\n";
        cout << " |---|---|---|---|---|---|---|---|\n";
    }
    cout << " | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |\n";
    cout << endl;
}

void ChessGame::displaySelectedChessPieceValidMovesConsole() const {
    cout << " |---|---|---|---|---|---|---|---|\n";
    for (int row = 7; row >= 0; row--) {
        cout << row + 1;
        for (int col = 0; col < 8; col++) {
            cout << "|";
            if (chessBoard[row][col] == nullptr) {
                if (selectedChessPieceValidMoves[row][col]) {
                    cout << "< >";
                }
                else {
                    cout << "   ";
                }
            }
            else {
                if (selectedChessPieceValidMoves[row][col] || ((row == selectedChessPiece->getRow()) && (col == selectedChessPiece->getCol()))) {
                    cout << "<" << chessBoard[row][col]->getImage() << ">";
                }
                else if ((chessBoard[row][col] == getPlayerKing(currentPlayer)) && getPlayerKing(currentPlayer)->isCheck()) {
                    cout << "!" << chessBoard[row][col]->getImage() << "!";
                }
                else {
                    cout << " " << chessBoard[row][col]->getImage() << " ";
                }
            }
        }
        cout << "|\n";
        cout << " |---|---|---|---|---|---|---|---|\n";
    }
    cout << " | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |\n";
    cout << endl;
}
