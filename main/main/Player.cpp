#include <iostream>
#include "Player.h"

Player::Player() {
	//InitialInitializer();
}

Player::Player(int color) {
	this->color = color;
	InitialInitializer();
}

void Player::SetColor(int color) {
	this->color = color;
}

int Player::GetColor() {
	return color;
}

void Player::InitialInitializer() {
	std::wstring NameOrder[][6] = { {Brook, Bknight, Bbishop, Bqueen, Bking, Bpawn}, {Wrook, Wknight, Wbishop, Wqueen, Wking, Wpawn} };
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 2; j++) {
			switch (i) {
			case 0:
				PiecesVec[i].push_back(&rook[j]);
				PiecesVec[i][j]->SetColor(color);
				PiecesVec[i][j]->SetName(NameOrder[color][0]);
				break;
			case 1:
				PiecesVec[i].push_back(&knight[j]);
				PiecesVec[i][j]->SetColor(color);
				PiecesVec[i][j]->SetName(NameOrder[color][1]);
				break;
			case 2:
				PiecesVec[i].push_back(&bishop[j]);
				PiecesVec[i][j]->SetColor(color);
				PiecesVec[i][j]->SetName(NameOrder[color][2]);
				break;
			}
		}
	}
	PiecesVec[4].push_back(&king);
	PiecesVec[4][0]->SetColor(color);
	PiecesVec[4][0]->SetName(NameOrder[color][4]);

	PiecesVec[3].push_back(&queen);
	PiecesVec[3][0]->SetColor(color);
	PiecesVec[3][0]->SetName(NameOrder[color][3]);

	for (int i = 0; i < 8; i++) {
		PiecesVec[5].push_back(&pawn[i]);
		PiecesVec[5][i]->SetColor(color);
		PiecesVec[5][i]->SetName(NameOrder[color][5]);
	}
}



Pieces* Player::MakePiece(char type) {
	std::unique_ptr<Pieces> piece;
	switch (type) {
	case 'r':
		piece = std::make_unique<Rook>();
		piece->SetName(color == WHITE ? Wrook : Brook); break;
	case 'b':
		piece = std::make_unique<Bishop>();
		piece->SetName(color == WHITE ? Wbishop : Bbishop); break;
	case 'n':
		piece = std::make_unique<Knight>();
		piece->SetName(color == WHITE ? Wknight : Bknight); break;
	default:
		piece = std::make_unique<Queen>();
		piece->SetName(color == WHITE ? Wqueen : Bqueen); break;
	}
	piece->SetColor(color);
	piece->HasMoved = true;
	Promoted.push_back(std::move(piece));
	return Promoted.back().get();
}
