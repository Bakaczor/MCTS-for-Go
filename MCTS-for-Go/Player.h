#pragma once

#include "Goban.h"

class Player {
	public:
	char Color;
	int Moves;
	int LastMove;

	Player(): Color(0), Moves(0), LastMove(-1) {}
	virtual int GetNextMove(const Goban& goban) { return -1; }
};