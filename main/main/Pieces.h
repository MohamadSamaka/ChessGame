#pragma once
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#define Wrook L"\u2656"
#define Wknight L"\u2658"
#define Wbishop L"\u2657"
#define Wking L"\u2654"
#define Wqueen L"\u2655"
#define Wpawn L"\u2659"
#define Brook L"\u265C"
#define Bknight L"\u265E"
#define Bbishop L"\u265D"
#define Bking L"\u265A"
#define Bqueen L"\u265B"
#define Bpawn L"\u265F"
#define WHITE 1
#define BLACK 0

class Pieces;
typedef std::vector<std::vector<Pieces*>> Grid; // the board, indexed [y][x]

inline bool IsInside(int x, int y) {
	return x >= 0 && x < 8 && y >= 0 && y < 8;
}

inline bool ColorChcker(int AColor, int TColor) {
	return AColor == TColor;
}

class Pieces
{
	std::wstring name;
protected:
	int color;
	bool AddMove(int x, int y, const Grid& b); // adds the cell if its empty or has an enemy, returns true if it was empty
	void SlideFiller(int x, int y, int dx, int dy, const Grid& b); // keeps walking in one direction until something blocks it
	bool PathIsClear(int x, int y, int tx, int ty, const Grid& b) const; // only for straight and diagonal lines
public:
	std::vector<std::vector<int>> PossibleMoves;
	bool HasMoved = false; // needed for castling
	virtual ~Pieces() {}
	void SetName(std::wstring name);
	void SetColor(int color);
	int GetColor();
	std::wstring GetName();
	void PrintName();
	virtual void PossibilitiesFiller(int x, int y, const Grid& b) = 0;
	virtual bool Attacks(int x, int y, int tx, int ty, const Grid& b) const = 0; // can the piece at (x, y) hit (tx, ty)?
	virtual char Symbol() const = 0; // k, q, r, b, n or p
};



class King :public Pieces
{
public:
	King() {};
	char Symbol() const override { return 'k'; }
	void PossibilitiesFiller(int x, int y, const Grid& b)override;
	bool Attacks(int x, int y, int tx, int ty, const Grid& b) const override;
};



class Queen :public Pieces
{
public:
	Queen() {};
	char Symbol() const override { return 'q'; }
	void PossibilitiesFiller(int x, int y, const Grid& b)override;
	bool Attacks(int x, int y, int tx, int ty, const Grid& b) const override;
};



class Bishop :public Pieces
{
public:
	Bishop() {};
	char Symbol() const override { return 'b'; }
	void PossibilitiesFiller(int x, int y, const Grid& b)override;
	bool Attacks(int x, int y, int tx, int ty, const Grid& b) const override;
};



class Knight :public Pieces
{
public:
	Knight() {};
	char Symbol() const override { return 'n'; }
	void PossibilitiesFiller(int x, int y, const Grid& b)override;
	bool Attacks(int x, int y, int tx, int ty, const Grid& b) const override;
};



class Rook :public Pieces
{
public:
	Rook() {};
	char Symbol() const override { return 'r'; }
	void PossibilitiesFiller(int x, int y, const Grid& b)override;
	bool Attacks(int x, int y, int tx, int ty, const Grid& b) const override;
};



class Pawn:public Pieces
{
public:
	Pawn() {};
	char Symbol() const override { return 'p'; }
	void PossibilitiesFiller(int x, int y, const Grid& b)override;
	bool Attacks(int x, int y, int tx, int ty, const Grid& b) const override;
};
