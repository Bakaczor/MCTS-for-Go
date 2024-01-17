#pragma once
#include <vector>

class Goban {
	public:
	int N;
	std::vector<char> Board;
	std::size_t PreviousHash;
	int Moves;
	int LastMove;
	float Komi;

	Goban(int n, std::size_t hash, float komi);
	Goban(int boardSize, int handicap, float komi);
	bool TryMakeMove(const char& color, const int& k);
	void PrintBoard() const;
	float CalculateScore(std::vector<char>& board) const;
	int CheckDame() const;

	protected:
	bool ValidateMove(const char& color, const int& k, const std::vector<char>& board);
	void MakeMove(const char& color, const int& k, std::vector<char>& board);
	bool FloodFillForElimination(const int& k, std::vector<char>& board) const;
	std::pair<char, int> FloodFillForScore(const int& k, std::vector<char>& board) const;

	private:
	void SetHandicaps(const int& boardSize, const int& handicap);
	bool IsEyeish(const int& k, const int& N, const char& color, const std::vector<char>& board) const;
	bool IsEye(const int& k, const int& N, const char& color, const std::vector<char>& board) const;
};