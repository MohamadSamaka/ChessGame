#include <cstdlib>
#include "Board.h"

Board::Board() {
}


void Board::InitialInitializer(std::vector<std::vector<Pieces*>> pieces, int color) {
	if (color == WHITE) {
		for (int i = 0; i < 5; i++)
			ChessBoard[0].push_back(pieces[i][0]);
		for (int i = 0, j = 2; i < 3; i++, j--)
			ChessBoard[0].push_back(pieces[j][1]);
		for (int i = 0; i < 8; i++)
			ChessBoard[1].push_back(pieces[5][i]);
	}
	else {
		for (int i = 0; i < 5; i++)
			ChessBoard[7].push_back(pieces[i][0]);
		for (int i = 0, j = 2; i < 3; i++, j--)
			ChessBoard[7].push_back(pieces[j][1]);
		for (int i = 0; i < 8; i++)
			ChessBoard[6].push_back(pieces[5][i]);
	}
	if (temp)
		for(int i = 2; i < 6; i++)
			for(int j = 0; j < 8; j++)
					ChessBoard[i].push_back(NULL);
	temp = false;
}



void Board::BoardPrinter(const std::vector<std::vector<int>>* Marks) {
	system("cls");
	std::wcout << "  a b c d e f g h\n";
	std::wcout << " -----------------\n";
	for (int i = 7; i >= 0; i--) // white sits at the bottom
	{
		bool Marked[8] = {};
		if (Marks != NULL)
			for (const auto& move : *Marks)
				if (move[0] == i)
					Marked[move[1]] = true;

		std::wcout << i + 1;
		for (int j = 0; j <= 8; j++) {
			// a piece that can be eaten gets > < around it, an empty cell you can go to gets a *
			bool Left = j > 0 && Marked[j - 1] && ChessBoard[i][j - 1] != NULL;
			bool Right = j < 8 && Marked[j] && ChessBoard[i][j] != NULL;
			std::wcout << (Right ? '>' : (Left ? '<' : '|'));
			if (j == 8)
				break;
			if (ChessBoard[i][j] != NULL)
				std::wcout << ChessBoard[i][j]->GetName();
			else
				std::wcout << (Marked[j] ? '*' : ' ');
		}
		std::wcout << i + 1 << std::endl;
		if (i > 0)
			std::wcout << " |-+-+-+-+-+-+-+-|\n";
	}
	std::wcout << " -----------------\n";
	std::wcout << "  a b c d e f g h\n";
}



bool Board::IsAttacked(int x, int y, int ByColor) {
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
			if (ChessBoard[i][j] != NULL && ChessBoard[i][j]->GetColor() == ByColor
				&& ChessBoard[i][j]->Attacks(j, i, x, y, ChessBoard))
				return true;
	return false;
}



bool Board::IsInCheck(int color) {
	int Enemy = (color == WHITE) ? BLACK : WHITE;
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
			if (ChessBoard[i][j] != NULL && ChessBoard[i][j]->GetColor() == color
				&& dynamic_cast<King*>(ChessBoard[i][j]) != NULL)
				return IsAttacked(j, i, Enemy);
	return false;
}



bool Board::LeavesKingInCheck(int x, int y, int tx, int ty) {
	Pieces* Moving = ChessBoard[y][x];
	// a pawn going diagonally to an empty cell is en passant, so the eaten pawn is beside it
	int EatY = (dynamic_cast<Pawn*>(Moving) != NULL && tx != x && ChessBoard[ty][tx] == NULL) ? y : ty;
	Pieces* Eaten = ChessBoard[EatY][tx];
	ChessBoard[EatY][tx] = NULL;
	ChessBoard[ty][tx] = Moving;
	ChessBoard[y][x] = NULL;
	bool InCheck = IsInCheck(Moving->GetColor());
	ChessBoard[y][x] = Moving;
	ChessBoard[ty][tx] = NULL;
	ChessBoard[EatY][tx] = Eaten;
	return InCheck;
}



void Board::CastlingFiller(int x, int y) {
	Pieces* king = ChessBoard[y][x];
	int Enemy = (king->GetColor() == WHITE) ? BLACK : WHITE;
	if (king->HasMoved || x != 4 || IsAttacked(x, y, Enemy)) // cant castle out of check
		return;

	for (int RookX : { 0, 7 }) {
		Pieces* rook = ChessBoard[y][RookX];
		if (dynamic_cast<Rook*>(rook) == NULL || rook->GetColor() != king->GetColor() || rook->HasMoved)
			continue;

		int dir = (RookX > x) ? 1 : -1;
		bool Free = true;
		for (int i = x + dir; i != RookX; i += dir)
			if (ChessBoard[y][i] != NULL)
				Free = false;

		// the king cant pass through an attacked cell, where it lands gets checked with the other moves
		if (Free && !IsAttacked(x + dir, y, Enemy))
			king->PossibleMoves.push_back({ y, x + 2 * dir });
	}
}



void Board::Move(int x, int y, int tx, int ty) {
	Pieces* Moving = ChessBoard[y][x];
	bool IsPawn = dynamic_cast<Pawn*>(Moving) != NULL;
	if (IsPawn && tx == EnPassantX && ty == EnPassantY)
		ChessBoard[y][tx] = NULL; // en passant

	ChessBoard[ty][tx] = Moving;
	ChessBoard[y][x] = NULL;
	Moving->HasMoved = true;

	EnPassantX = EnPassantY = -1;
	if (IsPawn && std::abs(ty - y) == 2) {
		EnPassantX = x;
		EnPassantY = (y + ty) / 2;
	}

	if (dynamic_cast<King*>(Moving) != NULL && std::abs(tx - x) == 2) { // castling, bring the rook too
		int RookX = (tx > x) ? 7 : 0;
		Move(RookX, y, (x + tx) / 2, y);
	}
}



void Board::EnPassantFiller(int x, int y) {
	if (EnPassantX != -1 && ChessBoard[y][x]->Attacks(x, y, EnPassantX, EnPassantY, ChessBoard))
		ChessBoard[y][x]->PossibleMoves.push_back({ EnPassantY, EnPassantX });
}
