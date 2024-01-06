#pragma once

#include "Player.h"

class HumanPlayer : public Player {
	public:
	HumanPlayer(const char& color);
	int GetNextMove(const Goban& goban) override;
};