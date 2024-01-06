#pragma once
#include <vector>

class Goban {
	public:
	int N;
	std::vector<char> Board;
	std::size_t PreviousHash;
	int Moves;

	Goban(const int& boardSize, const int& handicap, const float& komi);
	bool TryMakeMove(const char& color, const int& k);
	void PrintBoard() const;
	float CalculateScore() const;
	private:
	float _komi;
	void SetHandicaps(const int& boardSize, const int& handicap);
	bool ValidateMove(const char& color, const int& k) const;
	void MakeMove(const char& color, const int& k);
};