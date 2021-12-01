#include <cstdlib>
#include "Board.h"

Board::Board() {
	//InitialInitializer();
	/*BoardPrinter();*/
}


//void Board::InitialInitializer() {
//	int flip = 0;
//	int color[] = { WHITE, BLACK };
//	std::wstring order[][2] = { {Wrook, Brook}, {Wknight, Bknight}, {Wbishop, Bbishop}, {Wking, Bking}, {Wqueen, Bqueen},
//								{Wbishop, Bbishop}, {Wknight, Bknight}, {Wrook, Brook}, {Wpawn, Bpawn} };
//	int repeated[] = { 0,0,0,0,0,0 };
//	for (int i = 0; i < 8; i++) {
//		for (int j = 0; j < 8; j++) {
//			if (i == 0 || i == 7) {
//				switch (j)
//				{
//				case 0:
//					ChessBoard[i].push_back(&rook[repeated[0]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//					repeated[0] += 1;
//					break;
//				case 1:
//					ChessBoard[i].push_back(&knight[repeated[1]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//
//					repeated[1] += 1;
//					break;
//				case 2:
//					ChessBoard[i].push_back(&bishop[repeated[2]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//
//					repeated[2] += 1;
//					break;
//				case 3:
//					ChessBoard[i].push_back(&king[repeated[3]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//
//					repeated[3] += 1;
//					break;
//				case 4:
//					ChessBoard[i].push_back(&queen[repeated[4]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//					repeated[4] += 1;
//					break;
//				case 5:
//					ChessBoard[i].push_back(&bishop[repeated[2]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//					repeated[2] += 1;
//					break;
//				case 6:
//					ChessBoard[i].push_back(&knight[repeated[1]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//					repeated[1] += 1;
//					break;
//				case 7:
//					ChessBoard[i].push_back(&rook[repeated[0]]);
//					ChessBoard[i][j]->SetName(order[j][flip]);
//					ChessBoard[i][j]->SetColor(color[flip]);
//					repeated[0] += 1;
//					break;
//				}
//			}
//			else if (i == 1 || i == 6) {
//				ChessBoard[i].push_back(&pawn[repeated[5]]);
//				ChessBoard[i][j]->SetName(order[8][flip]);
//				ChessBoard[i][j]->SetColor(color[flip]);
//				repeated[5] += 1;
//			}
//			else
//				ChessBoard[i].push_back(NULL);
//		}
//		if (i == 1)
//			flip = 1;
//	}
//}


void Board::InitialInitializer(std::vector<std::vector<Pieces*>> pieces, int color) {
		//std::wstring order[][2] = { {Wrook, Brook}, {Wknight, Bknight}, {Wbishop, Bbishop}, {Wking, Bking}, {Wqueen, Bqueen},
		//						{Wbishop, Bbishop}, {Wknight, Bknight}, {Wrook, Brook}, {Wpawn, Bpawn} };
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


		//ChessBoard[0].push_back(pieces[i][1]);
		//for (int i = 0; i < 8; i++)
		//	if (color == WHITE)
		//		if (i == 0) {
		//			for (int j = 0; j < 5; j++)
		//				ChessBoard[i].push_back(pieces[j][0]);
		//			for (int a = 2, int d = 5; i >= 0; i--, d++)
		//				ChessBoard[i].push_back(pieces[a][1]);
		//		}
		//		else if (i == 2){
		//			for (int j = 0; j < 8; j++)
		//				ChessBoard[j].push_back(pieces[j][0]);
		//		}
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
