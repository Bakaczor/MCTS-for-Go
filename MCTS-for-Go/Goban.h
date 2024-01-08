#pragma once
#include <vector>

class Goban {
	public:
	int N;
	std::vector<char> Board;
	std::size_t PreviousHash;
	int Moves;

	Goban(int n, std::size_t hash, float komi);
	Goban(int boardSize, int handicap, float komi);
	bool TryMakeMove(const char& color, const int& k);
	void PrintBoard() const;
	float CalculateScore();

	protected:
	float _komi;
	bool ValidateMove(const char& color, const int& k);
	void MakeMove(const char& color, const int& k, std::vector<char>& board);
	bool FloodFillForElimination(const int& k, std::vector<char>& board);
	std::pair<char, int> FloodFillForScore(const int& k);

	private:
	void SetHandicaps(const int& boardSize, const int& handicap);
};