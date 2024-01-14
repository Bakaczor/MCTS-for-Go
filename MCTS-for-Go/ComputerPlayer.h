#pragma once
#include <chrono>

#include "Player.h"

namespace ch = std::chrono;

class ComputerPlayer : public Player {
	public:
	ComputerPlayer(char color, int s, ch::seconds t);
	int GetNextMove(const Goban& goban) override;
	private:
	int S;
	ch::nanoseconds T;
};