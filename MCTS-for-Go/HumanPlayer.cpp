#include "HumanPlayer.h"
#include "Utility.h"

HumanPlayer::HumanPlayer(char color): Player() {
	Color = color;
	IsReal = true;
}

int HumanPlayer::GetNextMove(const Goban& goban) {
	while (true) {
		if (Color == 'X') {
			std::cout << "[Black]: ";
		} else {
			std::cout << "[White]: ";
		}
		std::string move;
		std::cin >> move;
		if (move == "pass") {
			return -1;
		}
		std::optional<int> k = coord2k(move, goban.N);
		if (k.has_value()) {
			return k.value();
		}
		std::cout << "This move is not possible!" << std::endl;
	}
}