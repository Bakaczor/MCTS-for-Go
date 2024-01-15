#include "ComputerPlayer.h"
#include "State.h"
#include "Utility.h"

constexpr bool GPU = false;

ComputerPlayer::ComputerPlayer(char color, int s, ch::seconds t): Player(), S(s), T(t) {
	Color = color;
	IsReal = false;
}

int ComputerPlayer::GetNextMove(const Goban& goban) {
	if (Color == 'X') {
		std::cout << "[Black]: ";
	} else {
		std::cout << "[White]: ";
	}
	const int N2 = (goban.N - 2) * (goban.N - 2);
	// the opponent has passed or it is late game
	if (goban.LastMove == -1 || Moves > N2) {
		std::vector<char> board(goban.Board);
		float score = goban.CalculateScore(board);

		//  the opponent has passed and current player is winning
		if (goban.LastMove == -1 && ((Color = 'X' && score > 0) || (Color = 'O' && score < 0))) {
			std::cout << "pass";
			return -1;
		}
		// it is late game and difference between players is bigger than dame
		if (std::abs(score) > goban.CheckDame()) {
			std::cout << "pass";
			return -1;
		}
	}
	State root(goban.Board, goban.N, goban.PreviousHash, goban.Komi, Color, -1, nullptr);
	// there are no possible moves at root stage
	if (root.GetUndiscovered() == 0) {
		std::cout << "pass";
		return -1;
	}
	ch::steady_clock clock;
	auto start = clock.now();
	auto end = start;
	while ((end - start).count() < T.count()) {
		State* leaf = root.SelectLeaf();
		State* newChild = leaf->GetNewChild();
		if (GPU) {
			newChild->SimulateGPU(S);
		} else {
			newChild->SimulateCPU(S);
		}
		newChild->Backpropagate();
		end = clock.now();
	}
	int k = root.ReturnBestMove();
	std::optional<std::string> s = k2coord(k, goban.N);
	if (s.has_value()) {
		std::cout << s.value();
	}
	return k;
}