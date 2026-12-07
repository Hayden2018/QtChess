# QtChess

A two-player desktop Chess game built with **C++11** and **Qt Widgets** (originally developed for HKUST COMP2012H PA4).

## Features

- Full 8x8 interactive Qt Widgets chessboard (`MainWindow`, `GameWindow`, `Square`)
- Complete piece movement & legal-move validation for King, Queen, Rook, Bishop, Knight, and Pawn
- Special chess rules:
  - Kingside and queenside castling
  - En passant capture
  - Pawn promotion via interactive dialog (`PromotionDialog`)
  - Check, checkmate, and stalemate detection
- Bundled fonts and artwork via Qt resources (`resource.qrc`)

## Project Structure

```text
QtChess/
├── pa4_chess.pro        # qmake project file
├── main.cpp             # Application entry point
├── resource.qrc         # Bundled images and fonts
├── src/                 # Core chess engine (ChessGame, ChessPiece, King..Pawn)
├── ui/                  # Qt Widgets UI (MainWindow, GameWindow, Square, PromotionDialog)
├── fonts/               # Custom typography assets
└── images/              # UI image assets
```

## Build & Run

### Option 1: Qt Creator
1. Open `pa4_chess.pro` in **Qt Creator** (Qt 5.x with MSVC or MinGW kit).
2. Configure the project and click **Build & Run**.

### Option 2: Command Line (Windows — Qt 5.15 + MSVC)
Open a Visual Studio Developer Command Prompt (x64) with Qt's `bin` directory on `PATH`, then run:

```bat
mkdir build && cd build
qmake ..\pa4_chess.pro
nmake release
release\comp2012hpa4.exe
```

*(Ensure Qt's `bin` directory—e.g. `C:\Qt\5.15.2\msvc2019_64\bin`—is on `PATH` when launching the binary, or run `windeployqt release\comp2012hpa4.exe`.)*
