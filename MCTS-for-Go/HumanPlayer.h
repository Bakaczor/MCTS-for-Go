#pragma once

#include "Player.h"

class HumanPlayer : public Player {
	public:
	HumanPlayer(char& color);
	int GetNextMove(const Goban& goban) override;
};