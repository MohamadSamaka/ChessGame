#pragma once
#include <vector>
#include "Player.h"

class Board
{
public:
	Board();
	bool temp = true;
	int EnPassantX = -1, EnPassantY = -1; // the cell a pawn jumped over in the last move, -1 if none
	void InitialInitializer(std::vector<std::vector<Pieces*>>BPiec, int color);
	void BoardPrinter(const std::vector<std::vector<int>>* Marks = NULL); // Marks are cells to highlight
	void CastlingFiller(int x, int y); // adds the castling moves to the king at (x, y)
	void EnPassantFiller(int x, int y); // same thing for the pawn at (x, y)
	void Move(int x, int y, int tx, int ty); // moves a piece on the board for real
	bool IsAttacked(int x, int y, int ByColor); // is this cell under attack by that color
	bool IsInCheck(int color);
	bool LeavesKingInCheck(int x, int y, int tx, int ty); // tries the move, checks the king, then puts everything back
	std::vector<std::vector<Pieces*>> ChessBoard = { {}, {}, {}, {}, {}, {}, {}, {} };
};
