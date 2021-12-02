# ChessGame

A two player chess game that runs in the Windows console, written in C++.

## How to run

You need Windows, `g++` and GNU `make` (for example from [MSYS2](https://www.msys2.org/)).

| Command        | What it does                      |
|----------------|-----------------------------------|
| `make`         | compiles and links the game       |
| `make run`     | builds it and starts it           |
| `make clean`   | deletes everything that was built |
| `make rebuild` | builds everything from scratch    |

The game ends up in `build/chess.exe`.

It uses `io.h` and `system("cls")`, so it only works on Windows. If the pieces show up as
squares, change the console font to one that has the chess symbols.

## How to play

White starts. Type the cell of your piece and then where you want it to go.

| You type    | What happens                                      |
|-------------|---------------------------------------------------|
| `e2 e4`     | moves the piece from e2 to e4                     |
| `o-o`       | castling on the short side                        |
| `o-o-o`     | castling on the long side                         |
| `e7 e8 q`   | promotes a pawn (`q`, `r`, `b` or `n`)            |
| `moves e2`  | shows where the piece on e2 can go                |
| `history`   | shows all the moves of this game                  |
| `draw`      | offers a draw to the other player                 |
| `resign`    | gives up the game                                 |
| `help`      | shows the commands                                |
| `quit`      | closes the game                                   |

When you use `moves`, a `*` is an empty cell you can go to, and `>` `<` around a piece
means you can eat it.

## Rules

- all the normal piece moves
- check, checkmate and stalemate
- castling, en passant and pawn promotion
- draw by repeating a position 3 times, by the 50 moves rule, when nobody has enough
  pieces to checkmate, or by agreement

## The code (in `src`)

| File           | What's inside                                         |
|----------------|-------------------------------------------------------|
| `Pieces`       | every piece and how it moves                          |
| `Player`       | the pieces that belong to each player                 |
| `Board`        | the board, printing it, check, castling, en passant   |
| `Chess`        | the game itself: turns, input and how the game ends   |
| `Definistions` | the piece symbols and colors                          |
