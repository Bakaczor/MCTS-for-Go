#include <iostream>
#include <sstream>
#include <cmath>
#include <stack>

#include "Goban.h"
#include "Utility.h"

Goban::Goban(int n, std::size_t hash, float komi): N(n), PreviousHash(hash), Moves(0), _komi(komi) {}

Goban::Goban(int boardSize, int handicap, float komi): N(boardSize + 2), PreviousHash(0), Moves(0), _komi(komi) {
	Board = std::vector<char>(N * N);
	// initialize board
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			std::optional<int> k = ij2k(i, j, N);
			if (i == 0 || i == N - 1 || j == 0 || j == N - 1) {
				Board[k.value()] = ' ';
			} else {
				Board[k.value()] = '.';
			}
		}
	}
	SetHandicaps(boardSize, handicap);
}

bool Goban::TryMakeMove(const char& color, const int& k) {
	if (k == -1) { return true; }
	if (!ValidateMove(color, k)) {
		std::cout << "This move is prohibited!" << std::endl;
		return false;
	} else {
		PreviousHash = jenkins_hash(Board.data());
		MakeMove(color, k, Board);
		Moves++;
		return true;
	}
}

void Goban::PrintBoard() const {
	constexpr std::array<char, 19> alphabet = {
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J',
	'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S'
	};
	std::stringstream ss;
	for (int i = 0; i < N - 1; i++) {
		ss << std::endl;
		for (int j = 0; j < N - 1; j++) {
			if (i == 0) {
				if (j == 0) {
					ss << "   ";
				} else {
					ss << alphabet[j - 1] << "  ";
				}
			} else if (j == 0) {
				if (i == 1) {
					ss << std::endl;
				}
				if (i >= 2) {
					ss << " ";
					for (int l = 0; l < N - 2; l++) {
						ss << "  |";
					}
					ss << std::endl;
				}
				int num = N - i - 1;
				if (num < 10) {
					ss << " ";
				}
				ss << num << " ";
			} else {
				std::optional<int> k = ij2k(i, j, N);
				ss << Board[k.value()];
				if (j != N - 2) {
					ss << "--";
				}
			}
		}
	}
	ss << std::endl;
	std::system("cls");
	std::cout << ss.str() << std::endl;
}

float Goban::CalculateScore() {
	int black = 0, white = 0;
	for (int i = 0; i < Board.size(); i++) {
		if (Board[i] == 'X') {
			black++;
		} else if (Board[i] == 'O') {
			white++;
		} else if (Board[i] == '.') {
			std::pair<char, int> pair = FloodFillForScore(i);
			if (pair.first == 'X') {
				black += pair.second;
			} else if (pair.first == 'O') {
				white += pair.second;
			}
		}
	}
	return black - (white + _komi);
}

void Goban::SetHandicaps(const int& boardSize, const int& handicap) {
	if (handicap == 0) { return; }
	switch (boardSize) {
		case 9:
		{
			constexpr float ratio = static_cast<float>(9 * 9) / (19 * 19);
			int realHandicap = std::round(handicap * ratio);
			Board[ij2k(3, 7, N).value()] = 'X';
			if (realHandicap == 2) {
				Board[ij2k(7, 3, N).value()] = 'X';
			}
			break;
		}
		case 13:
		{
			constexpr float ratio = static_cast<float>(13 * 13) / (19 * 19);
			int realHandicap = std::round(handicap * ratio);
			Board[ij2k(4, 10, N).value()] = 'X';
			if (realHandicap >= 2) {
				Board[ij2k(10, 4, N).value()] = 'X';
			}
			if (realHandicap >= 3) {
				Board[ij2k(10, 10, N).value()] = 'X';
			}
			if (realHandicap == 4) {
				Board[ij2k(4, 4, N).value()] = 'X';
			}
			break;
		}
		case 19:
		{
			Board[ij2k(4, 16, N).value()] = 'X';
			Board[ij2k(16, 4, N).value()] = 'X';
			if (handicap >= 3) {
				Board[ij2k(16, 16, N).value()] = 'X';
			}
			if (handicap >= 4) {
				Board[ij2k(4, 4, N).value()] = 'X';
			}
			if (handicap >= 5) {
				Board[ij2k(10, 10, N).value()] = 'X';
			}
			if (handicap >= 6) {
				Board[ij2k(10, 4, N).value()] = 'X';
				Board[ij2k(10, 16, N).value()] = 'X';
				Board[ij2k(10, 10, N).value()] = '.';
			}
			if (handicap >= 7) {
				Board[ij2k(10, 10, N).value()] = 'X';
			}
			if (handicap >= 8) {
				Board[ij2k(4, 10, N).value()] = 'X';
				Board[ij2k(16, 10, N).value()] = 'X';
				Board[ij2k(10, 10, N).value()] = '.';
			}
			if (handicap == 9) {
				Board[ij2k(10, 10, N).value()] = 'X';
			}
			break;
		}
	}
}

bool Goban::ValidateMove(const char& color, const int& k) {
	// check if occupied
	if (Board[k] != '.') {
		return false;
	}

	// check Ko rule
	std::vector<char> copy(Board);
	MakeMove(color, k, copy);
	std::size_t hash = jenkins_hash(copy.data());
	if (hash == PreviousHash) {
		return false;
	}
	
	// check suicides
	for (int i = 0; i < copy.size(); i++) {
		if (copy[i] == color) {
			bool suicide = FloodFillForElimination(i, copy);
			if (suicide) {
				return false;
			}
		}
	}

	return true;
}

void Goban::MakeMove(const char& color, const int& k, std::vector<char>& board) {
	board[k] = color;
	char other = color == 'X' ? 'O' : 'X';
	for (int i = 0; i < board.size(); i++) {
		if (board[i] == other) {
			FloodFillForElimination(i, board);
		}
	}
}

bool Goban::FloodFillForElimination(const int& k, std::vector<char>& board) {
	std::vector<char> filled(board);
	char color = board[k];
	filled[k] = '#';
	std::vector<int> positions{ k };
	std::stack<int> bank;
	bank.push(k);
	bool hasLiberty = false;
	while (!bank.empty()) {
		int curr = bank.top();
		bank.pop();
		for (const int& pos : neighbours(curr, N)) {
			if (filled[pos] == color) {
				filled[pos] = '#';
				bank.push(pos);
				positions.push_back(pos);
			}
			if (filled[pos] == '.') {
				hasLiberty = true;
			}
		}
	}
	// if there is no liberty, clean the positions
	if (!hasLiberty) {
		for (const int& pos : positions) {
			board[pos] = '.';
		}
	}
	return !hasLiberty;
}

std::pair<char, int> Goban::FloodFillForScore(const int& k) {
	char color = Board[k];
	Board[k] = '#';
	int points = 1;
	std::stack<int> bank;
	bank.push(k);
	bool dame = false;
	char colorTouched = 0;
	while (!bank.empty()) {
		int curr = bank.top();
		bank.pop();
		for (const int& pos : neighbours(curr, N)) {
			if (Board[pos] == color) {
				Board[pos] = '#';
				bank.push(pos);
				points++;
			}
			if (Board[pos] == 'X' || Board[pos] == 'O') {
				if (colorTouched == 0) {
					colorTouched = Board[pos];
				} else if (colorTouched != Board[pos]) {
					dame = true;
				}
			}
		}
	}
	if (dame) {
		return std::make_pair(0, 0);
	} else {
		return std::make_pair(colorTouched, points);
	}
}
