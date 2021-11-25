#include "Pieces.h"

void Pieces::SetName(std::wstring name){
	this->name = name;
}


void Pieces::SetColor(int color) {
	this->color = color;
}


int Pieces::GetColor() {
	return this->color;
}

std::wstring Pieces::GetName() {
	return this->name;
}


void Pieces::PrintName() {
	std::wcout << this->name.c_str();
}


bool Pieces::AddMove(int x, int y, const Grid& b) {
	if (!IsInside(x, y))
		return false;
	if (b[y][x] == NULL) {
		this->PossibleMoves.push_back({ y, x });
		return true;
	}
	if (!ColorChcker(this->color, b[y][x]->GetColor()))
		this->PossibleMoves.push_back({ y, x });
	return false;
}


void Pieces::SlideFiller(int x, int y, int dx, int dy, const Grid& b) {
	for (int Tx = x + dx, Ty = y + dy; AddMove(Tx, Ty, b); Tx += dx, Ty += dy);
}


bool Pieces::PathIsClear(int x, int y, int tx, int ty, const Grid& b) const {
	int dx = (tx > x) - (tx < x), dy = (ty > y) - (ty < y);
	for (int Tx = x + dx, Ty = y + dy; Tx != tx || Ty != ty; Tx += dx, Ty += dy)
		if (b[Ty][Tx] != NULL)
			return false;
	return true;
}



void King::PossibilitiesFiller(int x, int y, const Grid& b) {
	for (int i = y - 1; i <= y + 1; i++)
		for (int j = x - 1; j <= x + 1; j++)
			if (i != y || j != x)
				AddMove(j, i, b);
}



void Queen::PossibilitiesFiller(int x, int y, const Grid& b) {
	// the queen is just a rook and a bishop together
	for (int dy = -1; dy <= 1; dy++)
		for (int dx = -1; dx <= 1; dx++)
			if (dx != 0 || dy != 0)
				SlideFiller(x, y, dx, dy, b);
}



void Bishop::PossibilitiesFiller(int x, int y, const Grid& b) {
	SlideFiller(x, y, 1, 1, b);
	SlideFiller(x, y, 1, -1, b);
	SlideFiller(x, y, -1, 1, b);
	SlideFiller(x, y, -1, -1, b);
}



void Knight::PossibilitiesFiller(int x, int y, const Grid& b) {
	for (int i = 1, j = 2; i <= 2; i++, j--) {
		AddMove(x + i, y + j, b);
		AddMove(x + i, y - j, b);
		AddMove(x - i, y + j, b);
		AddMove(x - i, y - j, b);
	}
}



void Rook::PossibilitiesFiller(int x, int y, const Grid& b) {
	SlideFiller(x, y, 1, 0, b);
	SlideFiller(x, y, -1, 0, b);
	SlideFiller(x, y, 0, 1, b);
	SlideFiller(x, y, 0, -1, b);
}



void Pawn::PossibilitiesFiller(int x, int y, const Grid& b) {
	int F = (color == WHITE) ? 1 : -1; // which way the pawn walks
	int StartRow = (color == WHITE) ? 1 : 6;
	int s = y + F;
	if (s < 0 || s > 7)
		return;

	for (int i = x - 1; i <= x + 1; i += 2) // eating
		if (IsInside(i, s) && b[s][i] != NULL && !ColorChcker(color, b[s][i]->GetColor()))
			this->PossibleMoves.push_back({ s, i });

	if (b[s][x] == NULL) {
		this->PossibleMoves.push_back({ s, x });
		if (y == StartRow && b[s + F][x] == NULL) // two steps only from the start, and only if nothing is in the way
			this->PossibleMoves.push_back({ s + F, x });
	}
}



bool King::Attacks(int x, int y, int tx, int ty, const Grid& b) const {
	int dx = std::abs(tx - x), dy = std::abs(ty - y);
	return dx <= 1 && dy <= 1 && (dx + dy) != 0;
}



bool Queen::Attacks(int x, int y, int tx, int ty, const Grid& b) const {
	int dx = std::abs(tx - x), dy = std::abs(ty - y);
	if ((dx + dy) == 0 || (dx != 0 && dy != 0 && dx != dy))
		return false;
	return PathIsClear(x, y, tx, ty, b);
}



bool Bishop::Attacks(int x, int y, int tx, int ty, const Grid& b) const {
	int dx = std::abs(tx - x), dy = std::abs(ty - y);
	return dx == dy && dx != 0 && PathIsClear(x, y, tx, ty, b);
}



bool Knight::Attacks(int x, int y, int tx, int ty, const Grid& b) const {
	return std::abs(tx - x) * std::abs(ty - y) == 2;
}



bool Rook::Attacks(int x, int y, int tx, int ty, const Grid& b) const {
	return (x == tx) != (y == ty) && PathIsClear(x, y, tx, ty, b);
}



bool Pawn::Attacks(int x, int y, int tx, int ty, const Grid& b) const {
	int F = (color == WHITE) ? 1 : -1;
	return ty == y + F && std::abs(tx - x) == 1; // pawns only eat diagonally
}
