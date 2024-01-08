#include <algorithm>

#include "State.h"
#include "Utility.h"

State::State(std::vector<char> board, int n, std::size_t hash, float komi, char color, State* parent): 
	Goban(n, hash, komi), Wins(0.0f), Visited(0), _color(color), _parent(parent) {
	Board = board;
	// TODO
	// fill _availibleMoves
}

int State::GetUndiscovered() {
	return _availibleMoves.size();
}

State& State::GetNewChild() {
	std::size_t hash = jenkins_hash(Board.data());
	// TODO
	// N, komi takie samo
	// color przeciwny
	// board nowy po wykonaniu ruchu, któy trzeba wylosować
	// parent to this
}

State& State::GetBestChild() {
	const float numerator = 2 * std::log(N);
	auto equation = [&numerator](const State& s) -> float {
		return s.Wins / s.Visited + std::sqrt(numerator / s.Visited);
	};

	State& bestState = _children.front();
	float bestResult = equation(bestState);
	auto findBest = [&equation, &bestState, &bestResult](const State& s) -> void {
		const float res = equation(s);
		if (res > bestResult) {
			bestResult = res;
			bestState = s;
		}
	};

	std::ranges::for_each(_children, findBest);
	return bestState;
}

void State::SimulateCPU(const int& s) {
	// TODO
	// run simulations and get their results
	// back propagate the results
}

void State::Backpropagate() {
	// TODO
}