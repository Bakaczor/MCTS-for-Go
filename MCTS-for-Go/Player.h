#pragma once
#include <iostream>

#include "Goban.h"

class Player {
	public:
	char Color;
	int Moves;
	int LastMove;
	bool IsReal;

	Player(): Color(0), Moves(0), LastMove(-1), IsReal(false) {}
	virtual ~Player() {};
	virtual int GetNextMove(const Goban& goban) = 0;
};