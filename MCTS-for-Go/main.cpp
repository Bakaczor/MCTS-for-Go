#include <iostream>
#include <cstdio>
#include <Windows.h>

#include "Setup.h"

int main(int argc, char* argv[]) {
	Setup setup(argc, argv);
	Goban board = setup.GetNewBoard();
	board.PrintBoard();
	int lastMove = 0, lastlastMove = 0;
	Player* player = setup.GetFirstPlayer();
	while (lastMove != -1 || lastlastMove != -1) {
		while (true) {
			int move = player->GetNextMove(board);
			if (board.TryMakeMove(player->Color, move)) {
				board.PrintBoard();
				board.Moves++;
				lastlastMove = lastMove;
				lastMove = move;
				player->Moves++;
				player->LastMove = move;
				break;
			}
		}
		player = setup.GetNextPlayer();
	}
	std::cout << "Score: " << board.CalculateScore() << std::endl;
}