#include <algorithm>
#include <numeric>

#include "State.h"
#include "Utility.h"

State::State(std::vector<char> board, int n, std::size_t hash, float komi, char color, int move, State* parent): 
	Goban(n, hash, komi), _wins(0.0f), _visited(0), _move(move), _color(color), _parent(parent) {
	Board = board;
	std::random_device rd;
	_randomEngine = std::mt19937(rd());

	const int N2 = N * N;
	for (int i = 0; i < N2; i++) {
		if (ValidateMove(_color, i, Board, PreviousHash)) {
			_availibleMoves.push_back(i);
		}
	}
	std::ranges::shuffle(_availibleMoves, _randomEngine);
}

int State::GetUndiscovered() {
	return _availibleMoves.size();
}

State* State::GetBestChild() {
	const float numerator = 2 * std::log(N);
	auto equation = [&numerator](const State& s) -> float {
		return s._wins / s._visited + std::sqrt(numerator / s._visited);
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
	return &bestState;
}

State* State::SelectLeaf() {
	State* node = this;
	while (node->GetUndiscovered() == 0) {
		// case of leaf node with no children
		if (node->_children.size() == 0) { break; }
		node = node->GetBestChild();
	}
	return node;
}

State* State::GetNewChild() {
	// if can't create a child, because there is no moves left
	// return itself for another simulation
	if (_availibleMoves.size() == 0) {
		return this;
	}
	std::size_t hash = jenkins_hash(Board.data());
	std::vector<char> newBoard = Board;
	int k = _availibleMoves.back();
	_availibleMoves.pop_back();
	MakeMove(_color, k, newBoard);
	char newColor = _color == 'X' ? 'O' : 'X';
	_children.push_back(State(newBoard, N, hash, Komi, newColor, k, this));
	State& s = _children.back();
	return &s;
}

void State::SimulateCPU(const int& s) {
	std::vector<int> allMoves(N * (N - 2));
	std::iota(allMoves.begin(), allMoves.end(), N);
	std::ranges::shuffle(allMoves, _randomEngine);
	std::vector<float> results(s, 0.0f);
	const int N252 = 2.5f * (N - 2) * (N - 2);

	for (int i = 0; i < s; i++) {
		std::vector<char> currentBoard(Board);

		int lastMove = 0, lastlastMove = 0, moves = 0;
		char currentColor = _color, otherColor = _color == 'X' ? 'O' : 'X';
		std::size_t previousHash = PreviousHash;

		while ((lastMove != -1 || lastlastMove != -1) && moves < N252) {
			int move = -1;
			auto it = allMoves.begin();
			while (it != allMoves.end()) {
				if (ValidateMove(currentColor, *it, currentBoard, previousHash)) {
					move = *it;
					MakeMove(currentColor, move, currentBoard);
					previousHash = jenkins_hash(currentBoard.data());
					std::ranges::shuffle(allMoves, _randomEngine);
					break;
				}
				it++;
			}
			lastlastMove = lastMove;
			lastMove = move;
			moves++;
			std::swap(currentColor, otherColor);
		}

		float score = CalculateScore(currentBoard);
		if (score < Komi) {
			results[i] = 0.5f;
		} else if (_color == 'X' && score > 0) {
			results[i] = 1.0f;
		} else if (_color == 'O' && score < 0) {
			results[i] = 1.0f;
		} else {
			results[i] = 0.0f;
		}
	}
	_wins += std::reduce(results.begin(), results.end(), 0.0f, std::plus<float>());
	_visited += s;
}

void State::SimulateGPU(const int& s, Tables& tables) {
	const float score = RunSimulations(Board, N, _color, PreviousHash, Komi, s, tables);
	_wins += score;
	_visited += s;
}

void State::Backpropagate() {
	State* node = this->_parent;
	int h = 1; // tree height
	while (node != nullptr) {
		h++;
		node = node->_parent;
	}
	bool flag = h % 2 == 1;
	int loses = _visited - _wins;
	node = this->_parent;
	while (node != nullptr) {
		if (flag) {
			node->_wins += _wins;
		}
		else {
			node->_wins += loses;
		}
		flag = !flag;
		node->_visited += _visited;
		node = node->_parent;
	}
}

int State::ReturnBestMove() {
	State* bestChild = GetBestChild();
	return bestChild->_move;
}