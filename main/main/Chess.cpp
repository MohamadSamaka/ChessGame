#include <cctype>
#include <cstdlib>
#include <string>
#include "Chess.h"
Chess::Chess() {
	//BlackPlayer.SetColor(BLACK);
	//WhitePlayer.SetColor(WHITE);
	GameOver = false;
	Promotion = 0;
	HalfMoves = 0;
	Turn = WHITE; // white always starts
	Report = ReportStatus::NONE;
	board.InitialInitializer(WhitePlayer.PiecesVec, WhitePlayer.GetColor());
	board.InitialInitializer(BlackPlayer.PiecesVec, BlackPlayer.GetColor());
	//CopyPosFiller();
	PossibilitiesFiller();
	Seen[PositionKey()] = 1;
	board.BoardPrinter();
}


//void Chess::CopyPosFiller() {
//	for (int y = 0; y < 8; y++)
//		for (int x = 0; x < 8; x++)
//			if (board.ChessBoard[y][x] != NULL)
//				CopyPos.push_back({ y, x , board.ChessBoard[y][x]->GetColor()});
//			else
//				CopyPos.push_back({ y, x , -1 });
//}



bool Chess::ReadSquare(const std::string& text, int pos, int& x, int& y) {
	x = text[pos] - 'a';
	y = text[pos + 1] - '1';
	return IsInside(x, y);
}



void Chess::ValidateInput() {
	std::wcout << "> ";
	std::string line;
	if (!std::getline(std::cin, line)) { // the input got closed, nothing more to read
		InputStatus = STATUS::QUIT;
		return;
	}

	std::string text; // the same line without spaces and in small letters
	for (char c : line)
		if (!isspace((unsigned char)c) && c != '-')
			text += (char)tolower((unsigned char)c);

	// castling can be typed as o-o (short side) or o-o-o (long side)
	std::string rank = (Turn == WHITE) ? "1" : "8";
	if (text == "oo" || text == "00")
		text = "e" + rank + "g" + rank;
	else if (text == "ooo" || text == "000")
		text = "e" + rank + "c" + rank;

	InputStatus = STATUS::INVALID;
	if (text == "quit" || text == "exit")
		InputStatus = STATUS::QUIT;
	else if (text == "help")
		Report = ReportStatus::HELP;
	else if (text == "resign")
		Resign();
	else if (text == "draw")
		OfferDraw();
	else if (text == "history")
		Report = ReportStatus::HISTORY;
	else if (text.size() == 7 && text.compare(0, 5, "moves") == 0 && ReadSquare(text, 5, cx_int, cy))
		Report = ReportStatus::SHOWMOVES;
	else if ((text.size() == 4 || (text.size() == 5 && std::string("qrbn").find(text[4]) != std::string::npos))
		&& ReadSquare(text, 0, cx_int, cy) && ReadSquare(text, 2, tx_int, ty)) {
		Promotion = (text.size() == 5) ? text[4] : 0;
		InputStatus = STATUS::VALID;
	}
	else
		Report = ReportStatus::BADINPUT;
}



void Chess::PossibilitiesFiller(){
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++) {
			Pieces* piece = board.ChessBoard[y][x];
			if (piece == NULL)
				continue;
			piece->PossibleMoves.clear(); // old moves are not valid after the board changed
			if (piece->GetColor() != Turn)
				continue; // only the player who moves now needs moves
			piece->PossibilitiesFiller(x, y, board.ChessBoard);
			if (dynamic_cast<King*>(piece) != NULL)
				board.CastlingFiller(x, y);
			if (dynamic_cast<Pawn*>(piece) != NULL)
				board.EnPassantFiller(x, y);
			RemoveIllegalMoves(x, y);
		}
}



void Chess::RemoveIllegalMoves(int x, int y) {
	Pieces* piece = board.ChessBoard[y][x];
	std::vector<std::vector<int>> Legal;
	for (const auto& move : piece->PossibleMoves)
		if (!board.LeavesKingInCheck(x, y, move[1], move[0]))
			Legal.push_back(move);
	piece->PossibleMoves = Legal;
}



bool Chess::ValidateMove() {
	bool ValidOrNot = false;
	Report = ReportStatus::FAIL;
	//std::wcout << board.ChessBoard[cy][cx_int]->PossibleMoves.size();
	if (board.ChessBoard[cy][cx_int] == NULL) {
		Report = ReportStatus::EMPTY;
		//return false;
	}
	else if (board.ChessBoard[cy][cx_int]->GetColor() != Turn)
		Report = ReportStatus::WRONGTURN;
	else
		for (size_t i = 0; i < board.ChessBoard[cy][cx_int]->PossibleMoves.size(); i++)
			if (board.ChessBoard[cy][cx_int]->PossibleMoves[i][0] == ty &&
				board.ChessBoard[cy][cx_int]->PossibleMoves[i][1] == tx_int) {
				ValidOrNot = true;
				Report = ReportStatus::SUCCESSFUL;
			}
	if (ValidOrNot && Promotion != 0 && !IsPromotionMove()) { // typed a new piece for a normal move
		Report = ReportStatus::FAIL;
		return false;
	}
	return ValidOrNot;
}



bool Chess::IsPromotionMove() {
	return dynamic_cast<Pawn*>(board.ChessBoard[cy][cx_int]) != NULL && (ty == 0 || ty == 7);
}



char Chess::AskPromotion() {
	std::string answer;
	while (true) {
		std::wcout << "your pawn made it! pick q (queen), r (rook), b (bishop) or n (knight) > ";
		if (!std::getline(std::cin, answer))
			return 'q';
		if (!answer.empty()) {
			char type = (char)tolower((unsigned char)answer[0]);
			if (std::string("qrbn").find(type) != std::string::npos)
				return type;
		}
	}
}



void Chess::MovePiece() {
	bool Promoting = IsPromotionMove();
	Pieces* Moving = board.ChessBoard[cy][cx_int];
	Pieces* Victim = board.ChessBoard[ty][tx_int];
	if (Victim == NULL && Moving->Symbol() == 'p' && tx_int != cx_int)
		Victim = board.ChessBoard[cy][tx_int]; // en passant
	bool Irreversible = Victim != NULL || Moving->Symbol() == 'p';

	std::string text; // how the move goes into the history
	if (Moving->Symbol() == 'k' && std::abs(tx_int - cx_int) == 2)
		text = (tx_int > cx_int) ? "o-o" : "o-o-o";
	else
		text = CellName(cx_int, cy) + (Victim != NULL ? "x" : "-") + CellName(tx_int, ty);
	if (Victim != NULL)
		Captured[Turn] += Victim->GetName();

	board.Move(cx_int, cy, tx_int, ty);
	if (Promoting) {
		if (Promotion == 0)
			Promotion = AskPromotion();
		Player& player = (Turn == WHITE) ? WhitePlayer : BlackPlayer;
		board.ChessBoard[ty][tx_int] = player.MakePiece(Promotion);
		text += std::string("=") + Promotion;
	}
	Turn = (Turn == WHITE) ? BLACK : WHITE;
	//CopyPos.clear();
	//CopyPosFiller();
	PossibilitiesFiller();
	if (Irreversible) { // old positions can never come back after this
		HalfMoves = 0;
		Seen.clear();
	}
	else
		HalfMoves++;
	Seen[PositionKey()]++;
	if (board.IsInCheck(Turn))
		text += HasAnyMove() ? "+" : "#";
	History.push_back(text);
	CheckGameEnd();
	//board.ChessBoard[ty][tx_int]->PossibilitiesFiller(tx_int, ty);
}



bool Chess::HasAnyMove() {
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++)
			if (board.ChessBoard[y][x] != NULL && board.ChessBoard[y][x]->GetColor() == Turn
				&& !board.ChessBoard[y][x]->PossibleMoves.empty())
				return true;
	return false;
}



void Chess::CheckGameEnd() {
	if (!HasAnyMove())
		Result = board.IsInCheck(Turn) ? L"checkmate! " + EnemyName() + L" wins" : std::wstring(L"stalemate! its a draw");
	else if (NotEnoughPieces())
		Result = L"draw! nobody has enough pieces to checkmate";
	else if (HalfMoves >= 100)
		Result = L"draw! 50 moves without eating or moving a pawn";
	else if (Seen[PositionKey()] >= 3)
		Result = L"draw! the same position showed up 3 times";
	else
		return;
	GameOver = true;
}



std::string Chess::PositionKey() {
	std::string key;
	bool CanEnPassant = false;
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++) {
			Pieces* piece = board.ChessBoard[y][x];
			if (piece == NULL) {
				key += '.';
				continue;
			}
			key += (piece->GetColor() == WHITE) ? (char)toupper(piece->Symbol()) : piece->Symbol();
			// a rook that can still castle makes it a different position
			Pieces* king = board.ChessBoard[y][4];
			if (piece->Symbol() == 'r' && !piece->HasMoved && (x == 0 || x == 7) && king != NULL
				&& king->Symbol() == 'k' && king->GetColor() == piece->GetColor() && !king->HasMoved)
				key += '*';
			if (piece->Symbol() == 'p')
				for (const auto& move : piece->PossibleMoves)
					if (move[0] == board.EnPassantY && move[1] == board.EnPassantX)
						CanEnPassant = true;
		}
	key += (Turn == WHITE) ? 'w' : 'b';
	if (CanEnPassant)
		key += std::to_string(board.EnPassantX);
	return key;
}



bool Chess::NotEnoughPieces() {
	int Knights = 0, LightBishops = 0, DarkBishops = 0;
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++) {
			if (board.ChessBoard[y][x] == NULL)
				continue;
			switch (board.ChessBoard[y][x]->Symbol()) {
			case 'k': break;
			case 'n': Knights++; break;
			case 'b': ((x + y) % 2 ? LightBishops : DarkBishops)++; break;
			default: return false; // a pawn, rook or queen can still win
			}
		}
	if (Knights + LightBishops + DarkBishops <= 1)
		return true;
	return Knights == 0 && (LightBishops == 0 || DarkBishops == 0);
}



void Chess::OfferDraw() {
	if (AskYesNo(EnemyName() + L", " + TurnName() + L" offers a draw, do you accept?")) {
		GameOver = true;
		Result = L"draw by agreement";
		Report = ReportStatus::NONE;
	}
	else
		Report = ReportStatus::REFUSED;
}



void Chess::Resign() {
	GameOver = true;
	Result = TurnName() + L" resigned, " + EnemyName() + L" wins";
	Report = ReportStatus::NONE;
}



bool Chess::IsGameOver() {
	return GameOver;
}



bool Chess::AskYesNo(const std::wstring& question) {
	std::wcout << question << " (y/n) > ";
	std::string answer;
	if (!std::getline(std::cin, answer))
		return false;
	return !answer.empty() && tolower((unsigned char)answer[0]) == 'y';
}



std::wstring Chess::TurnName() {
	return Turn == WHITE ? L"white" : L"black";
}



std::wstring Chess::EnemyName() {
	return Turn == WHITE ? L"black" : L"white";
}



void Chess::PrintHelp() {
	std::wcout << "type the cell of your piece then where you want it to go, for example: e2 e4\n";
	std::wcout << "o-o / o-o-o - castling short / long (or just move the king two cells)\n";
	std::wcout << "e7 e8 q - promote a pawn (q, r, b or n), if you dont type it the game asks\n";
	std::wcout << "moves e2 - shows where the piece on e2 can go\n";
	std::wcout << "history - shows all the moves of this game\n";
	std::wcout << "help - shows this\n";
	std::wcout << "draw - offer a draw\n";
	std::wcout << "resign - give up this game\n";
	std::wcout << "quit - closes the game\n";
}



std::string Chess::CellName(int x, int y) {
	std::string name;
	name += (char)('a' + x);
	name += (char)('1' + y);
	return name;
}



void Chess::PrintMoves(int x, int y) {
	const auto& moves = board.ChessBoard[y][x]->PossibleMoves;
	if (moves.empty()) {
		std::wcout << "[-] this piece cant go anywhere right now\n";
		return;
	}
	std::wcout << "[?] " << CellName(x, y).c_str() << " can go to:";
	for (const auto& move : moves)
		std::wcout << " " << CellName(move[1], move[0]).c_str();
	std::wcout << "\n";
}



void Chess::PrintHistory() {
	if (History.empty()) {
		std::wcout << "no moves yet\n";
		return;
	}
	for (size_t i = 0; i < History.size(); i += 2) {
		std::wcout << i / 2 + 1 << ". " << History[i].c_str();
		if (i + 1 < History.size())
			std::wcout << "   " << History[i + 1].c_str();
		std::wcout << "\n";
	}
}



void Chess::PrintCaptured() {
	if (!Captured[WHITE].empty())
		std::wcout << "white ate: " << Captured[WHITE] << "\n";
	if (!Captured[BLACK].empty())
		std::wcout << "black ate: " << Captured[BLACK] << "\n";
	if (!History.empty())
		std::wcout << "last move: " << History.back().c_str() << "\n";
}



void Chess::BoardPrintWithReport(){
	const std::vector<std::vector<int>>* Marks = NULL;
	if (Report == ReportStatus::SHOWMOVES) {
		if (board.ChessBoard[cy][cx_int] == NULL)
			Report = ReportStatus::EMPTY;
		else if (board.ChessBoard[cy][cx_int]->GetColor() != Turn)
			Report = ReportStatus::WRONGTURN;
		else
			Marks = &board.ChessBoard[cy][cx_int]->PossibleMoves;
	}
	board.BoardPrinter(Marks);
	PrintCaptured();
	switch (Report) {
	case ReportStatus::SHOWMOVES:
		PrintMoves(cx_int, cy); break;
	case ReportStatus::HISTORY:
		PrintHistory(); break;
	case ReportStatus::NONE:
		break;
	case ReportStatus::EMPTY:
		std::wcout << "[-] You picked an empty cell! - try again now!\n"; break;
	case ReportStatus::SUCCESSFUL:
		std::wcout << "[+] The piece has been moved successfully! - do you next move now\n"; break;
	case ReportStatus::FAIL:
		std::wcout << "[-] Make sure from your move - try again now!\n"; break;
	case ReportStatus::WRONGTURN:
		std::wcout << "[-] This is not your piece! - try again now!\n"; break;
	case ReportStatus::BADINPUT:
		std::wcout << "[-] Please enter a valid value ! (example: e2 e4)\n"; break;
	case ReportStatus::HELP:
		PrintHelp(); break;
	case ReportStatus::REFUSED:
		std::wcout << "[-] no draw, keep playing\n"; break;
	}
	if (GameOver) {
		std::wcout << "[*] " << Result << "\n";
		return;
	}
	if (board.IsInCheck(Turn))
		std::wcout << "[!] check! your king is in danger\n";
	std::wcout << TurnName() << "'s turn\n";
}
