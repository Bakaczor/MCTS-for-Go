#pragma once

#include "Goban.h"

class State : public Goban {
	bool TryMakeMove(const char& color, const int& k) = delete;
	void PrintBoard() const = delete;

	State(std::vector<char> board, int N);

	// TODO : finish class
};