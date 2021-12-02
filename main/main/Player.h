#pragma once
#include <iostream>
#include <memory>
#include "Pieces.h"

class Player{
	int color;
	Rook rook[2]; Knight knight[2]; Bishop bishop[2]; King king; Queen queen; Pawn pawn[8]; // making the pieces
	std::vector<std::unique_ptr<Pieces>> Promoted; // the extra pieces that pawns turn into
public:
	Player();
	Player(int color);
	void InitialInitializer();
	std::vector<std::vector<Pieces*>> PiecesVec = { {}, {}, {}, {}, {}, {} };
	int GetColor();
	void SetColor(int color);
	Pieces* MakePiece(char type); // q, r, b or n
};
