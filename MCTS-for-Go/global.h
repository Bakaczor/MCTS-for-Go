#pragma once

#include <vector>

struct Tables {
	char* d_board = nullptr;
	int* d_allMove = nullptr;
	char* d_boards = nullptr;
	int* d_allMoves = nullptr;
	float* d_results = nullptr;
};

void checkCUDAError(const char* msg, int line = -1);

float RunSimulations(const std::vector<char>& board,
					 const int& N,
					 const char& color,
					 const unsigned long long previousHash,
					 const float& komi,
					 const int& s,
					 Tables& tables);