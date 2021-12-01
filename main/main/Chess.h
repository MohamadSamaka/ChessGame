#pragma once
#include <map>
#include <string>
#include <vector>
#include "Board.h"
//#include "Players.h"
//#include "Player.h"

class Chess
{
protected:
	int cy, ty, cx_int, tx_int; //coords variables
	bool GameOver;
	std::wstring Result; // how the game ended
	int Turn; // who plays now, WHITE or BLACK
	char Promotion; // what the pawn should turn into, 0 if not typed
	int HalfMoves; // moves since someone ate or moved a pawn (50 moves rule)
	std::map<std::string, int> Seen; // how many times each position showed up
	std::string PositionKey();
	bool NotEnoughPieces();
	void OfferDraw();
	//std::vector<std::vector<int>>CopyPos = {}; /*Stores The Coords Of Already Exist Pieces, These Coords Gonna Be Avoided
	//										   When We Make The Possible Moves*/
	//Player WhitePlayer;
	//Board board;
	//Player BlackPlayer(1);
	//Player WhitePlayer(WHITE);
	bool ReadSquare(const std::string& text, int pos, int& x, int& y); // turns something like "e2" into coords
	void PrintHelp();
	void RemoveIllegalMoves(int x, int y); // drops the moves that leave the king in check
	bool HasAnyMove();
	void CheckGameEnd();
	void Resign();
	char AskPromotion();
	bool IsPromotionMove();
	std::vector<std::string> History; // all the moves of this game
	std::wstring Captured[2]; // what every player ate, indexed by color
	std::string CellName(int x, int y);
	void PrintMoves(int x, int y);
	void PrintHistory();
	void PrintCaptured();
public:
	Player WhitePlayer{ 1 };
	Player BlackPlayer{ 0 };
	//Player WhitePlayer;
	Board board;
	enum class STATUS { VALID, INVALID, QUIT }; //Input Status
	enum class ReportStatus {NONE, SUCCESSFUL, FAIL, EMPTY, WRONGTURN, BADINPUT, HELP, REFUSED, SHOWMOVES, HISTORY}; //Result Of Tying To Move Piece
	STATUS InputStatus;
	ReportStatus Report;
	Chess();
	void PossibilitiesFiller();
	//void CopyPosFiller();
	bool ValidateMove();
	void MovePiece();
	void BoardPrintWithReport();
	void ValidateInput();
	std::wstring TurnName();
	std::wstring EnemyName(); // the one who is waiting
	bool IsGameOver();
	bool AskYesNo(const std::wstring& question);
};
