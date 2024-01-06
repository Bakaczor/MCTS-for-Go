#include "ComputerPlayer.h"

constexpr bool GPU = false;

ComputerPlayer::ComputerPlayer(char color, int s, std::chrono::seconds t): Player(), S(s), T(t) {
	Color = color;
}

int ComputerPlayer::GetNextMove(const Goban& goban) {
	// TODO : MCTS algorithm
	return -1;
}