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
				lastlastMove = lastMove;
				lastMove = move;
				player->Moves++;
				player->LastMove = move;
				break;
			}
		}
		player = setup.GetNextPlayer();
	}
	const float score = board.CalculateScore();
	std::cout << "Score: " << score << std::endl;
	if (score > 0) {
		std::cout << "Black has won!" << std::endl;
	} else {
		std::cout << "White has won!" << std::endl;
	}
}