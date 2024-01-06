#include <iostream>
#include <sstream>
#include <cmath>

#include "Goban.h"
#include "Utility.h"

Goban::Goban(const int& boardSize, const int& handicap, const float& komi):
	N(boardSize + 2), PreviousHash(0), Moves(0), _komi(komi) {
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
	if (!ValidateMove(color, k)) {
		std::cout << "This move is prohibited!";
		return false;
	} else {
		MakeMove(color, k);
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
					ss << "  ";
				} else {
					ss << alphabet[j - 1] << "  ";
				}
			} else if (j == 0) {
				if (i >= 2) {
					for (int l = 0; l < N - 2; l++) {
						ss << "  |";
					}
					ss << std::endl;
				}
				int num = N - i - 1;
				if (num < 10) {
					ss << " ";
				}
				ss << num;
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
	std::cout << ss.str();
}

float Goban::CalculateScore() const {
	// TODO
	return _komi;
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

bool Goban::ValidateMove(const char& color, const int& k) const {
	// TODO
	return true;
}

void Goban::MakeMove(const char& color, const int& k) {
	Board[k] = color;
	// TODO
}