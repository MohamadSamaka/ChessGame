#include <iostream>
#include <io.h>
#include <fcntl.h>
#include "Chess.h"
//#include <limits>
int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
    Chess obj;
	std::wcout << "white starts, do your move ! (example: e2 e4, or type help)\n";
	while (true) // keeps the game running
	{
		obj.ValidateInput();
		if (obj.InputStatus == Chess::STATUS::QUIT)
			break;
		if (obj.InputStatus == Chess::STATUS::VALID)
		{
			if (obj.ValidateMove())
				obj.MovePiece();
		}
		obj.BoardPrintWithReport();
	}
	return 0;
}
