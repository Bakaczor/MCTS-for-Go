#pragma once

#include "Goban.h"

class State : public Goban {
	bool TryMakeMove(const char& color, const int& k) = delete;
	void PrintBoard() const = delete;

	public:
	float Wins;
	int Visited;


	State(std::vector<char> board, int N, std::size_t hash, float komi, char color, State* parent);
	int GetUndiscovered();
	State& GetNewChild();
	State& GetBestChild();
	void SimulateCPU(const int& s);
	//void SimulateGPU();
	void Backpropagate();

	private:
	char _color;
	State* _parent;
	std::vector<int> _availibleMoves;
	std::vector<State> _children;
};