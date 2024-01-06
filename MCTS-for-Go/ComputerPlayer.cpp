#include "ComputerPlayer.h"

constexpr bool GPU = false;

ComputerPlayer::ComputerPlayer(const char& color, int& s, std::chrono::seconds& t): Player(), S(s), T(t) {
	Color = color;
}

int ComputerPlayer::GetNextMove(const Goban& goban) {
	// TODO - MCTS
	return -1;
}