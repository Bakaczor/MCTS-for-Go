#pragma once
#include <chrono>

#include "Player.h"
#include "global.h"

namespace ch = std::chrono;

class ComputerPlayer : public Player {
	public:
	ComputerPlayer(char color, int s, ch::seconds t, int N);
	int GetNextMove(const Goban& goban) override;
	private:
	int S;
	ch::nanoseconds T;
	std::vector<long long> _simulation;
	Tables _tables;
	~ComputerPlayer();
};