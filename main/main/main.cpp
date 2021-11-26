#include <iostream>
#include <io.h>
#include <fcntl.h>
#include "Chess.h"
//#include <limits>
int main()
{
	_setmode(_fileno(stdout), _O_U16TEXT);
	bool PlayAgain = true;
	while (PlayAgain)
	{
		Chess obj;
		std::wcout << "white starts, do your move ! (example: e2 e4, or type help)\n";
		while (!obj.IsGameOver()) // keeps the game running
		{
			obj.ValidateInput();
			if (obj.InputStatus == Chess::STATUS::QUIT)
				return 0;
			if (obj.InputStatus == Chess::STATUS::VALID)
			{
				if (obj.ValidateMove())
					obj.MovePiece();
			}
			obj.BoardPrintWithReport();
		}
		PlayAgain = obj.AskYesNo(L"play again?");
	}
	return 0;
}
