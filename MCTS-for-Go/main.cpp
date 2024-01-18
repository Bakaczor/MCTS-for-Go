#include <iostream>
#include <cstdio>
#include <thread>
#include <cuda_runtime.h>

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
			if (!player->IsReal) {
				// delay to see, what did computer player answer
				//std::this_thread::sleep_for(std::chrono::seconds(1));
			}
			if (board.TryMakeMove(player->Color, move)) {
				lastlastMove = lastMove;
				lastMove = move;
				player->Moves++;
				player->LastMove = move;
				board.PrintBoard();
				break;
			}
		}
		player = setup.GetNextPlayer();
	}
	const float score = board.CalculateScore(board.Board);
	std::cout << "Score: " << score << std::endl;
	if (score > 0) {
		std::cout << "Black has won!" << std::endl;
	} else {
		std::cout << "White has won!" << std::endl;
	}
	return 0;
}