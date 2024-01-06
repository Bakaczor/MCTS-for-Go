#pragma once
#include <chrono>

#include "Player.h"

class ComputerPlayer : public Player {
	public:
	ComputerPlayer(char& color, int& s, std::chrono::seconds& t);
	int GetNextMove(const Goban& goban) override;
	private:
	int S;
	std::chrono::seconds T;
};