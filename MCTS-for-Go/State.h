#pragma once
#include <random>

#include "Goban.h"
#include "global.h"

class State : public Goban {
	bool TryMakeMove(const char& color, const int& k) = delete;
	void PrintBoard() const = delete;

	public:
	State(std::vector<char> board, int N, std::size_t hash, float komi, char color, int move, State* parent);
	State* SelectLeaf();
	int GetUndiscovered();
	State* GetBestChild();
	State* GetNewChild();
	void SimulateCPU(const int& s);
	void SimulateGPU(const int& s, Tables& tables);
	void Backpropagate();
	int ReturnBestMove();

	private:
	float _wins;
	int _visited;
	int _move;
	char _color;
	State* _parent;
	std::vector<int> _availibleMoves;
	std::vector<State> _children;
	std::mt19937 _randomEngine;
};