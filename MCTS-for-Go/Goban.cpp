#include <iostream>
#include <sstream>
#include <cmath>
#include <stack>

#include "Goban.h"
#include "Utility.h"

Goban::Goban(int n, std::size_t hash, float komi): N(n), PreviousHash(hash), Moves(0), LastMove(0), Komi(komi) {}

Goban::Goban(int boardSize, int handicap, float komi): N(boardSize + 2), PreviousHash(0), Moves(0), LastMove(0), Komi(komi) {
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
	if (k == -1) { 
		LastMove = k;
		return true; 
	}
	if (!ValidateMove(color, k, Board, PreviousHash)) {
		std::cout << "This move is prohibited!" << std::endl;
		return false;
	} else {
		PreviousHash = jenkins_hash(Board.data());
		MakeMove(color, k, Board);
		LastMove = k;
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

float Goban::CalculateScore(std::vector<char>& board) const {
	int black = 0, white = 0;
	for (int i = 0; i < board.size(); i++) {
		if (board[i] == 'X') {
			black++;
		} else if (board[i] == 'O') {
			white++;
		} else if (board[i] == '.') {
			std::pair<char, int> pair = FloodFillForScore(i, board);
			if (pair.first == 'X') {
				black += pair.second;
			} else if (pair.first == 'O') {
				white += pair.second;
			}
		}
	}
	return black - (white + Komi);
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

bool Goban::ValidateMove(const char& color, const int& k, const std::vector<char>& board, std::size_t previousHash) {
	// check if occupied
	if (board[k] != '.') {
		return false;
	}

	// check if eye
	if (IsEye(k, color, board)) {
		return false;
	}

	// check Ko rule
	std::vector<char> copy(board);
	MakeMove(color, k, copy);
	std::size_t hash = jenkins_hash(copy.data());
	if (hash == previousHash) {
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

bool Goban::FloodFillForElimination(const int& k, std::vector<char>& board) const {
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

std::pair<char, int> Goban::FloodFillForScore(const int& k, std::vector<char>& board) const {
	char color = board[k];
	board[k] = '#';
	int points = 1;
	std::stack<int> bank;
	bank.push(k);
	bool dame = false;
	char colorTouched = 0;
	while (!bank.empty()) {
		int curr = bank.top();
		bank.pop();
		for (const int& pos : neighbours(curr, N)) {
			if (board[pos] == color) {
				board[pos] = '#';
				bank.push(pos);
				points++;
			}
			if (board[pos] == 'X' || board[pos] == 'O') {
				if (colorTouched == 0) {
					colorTouched = board[pos];
				} else if (colorTouched != board[pos]) {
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

int Goban::CheckDame() const {
	std::vector<char> board(Board);
	int dame = 0;

	for (int k = 0; k < N; k++) {
		if (board[k] == '.') {
			char color = board[k];
			board[k] = '#';
			int currDame = 1;

			std::stack<int> bank;
			bank.push(k);
			char colorTouched = 0;
			while (!bank.empty()) {
				int curr = bank.top();
				bank.pop();
				bool flag = false;
				for (const int& pos : neighbours(curr, N)) {
					if (board[pos] == color) {
						board[pos] = '#';
						currDame++;
						bank.push(pos);
					}
					if (board[pos] == 'X' || board[pos] == 'O') {
						if (colorTouched == 0) {
							colorTouched = board[pos];
						} else if (colorTouched != board[pos]) {
							currDame = 0;
							flag = true;
							break;
						}
					}
				}
				if (flag) { break; }
			}
			dame += currDame;
		}
	}
	return dame;
}

bool Goban::IsEyeish(const int& k, const char& color, const std::vector<char>& board) const {
	bool flag = true;
	for (const int& i : neighbours(k, N)) {
		if (!(board[i] == color || board[i] == ' ')) {
			flag = false;
			break;
		}
	}
	return flag;
}

bool Goban::IsEye(const int& k, const char& color, const std::vector<char>& board) const {
	if (!IsEyeish(k, color, board)) { return false; }
	bool flag = true;
	int notColor = 0;
	for (const int& i : diagonal_neighbours(k, N)) {
		if (!(board[i] == color || board[i] == ' ')) {
			notColor++;
		}
		if (notColor > 1) {
			flag = false;
			break;
		}
	}
	return flag;
}