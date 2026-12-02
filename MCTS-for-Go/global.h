#pragma once

#include <vector>

/**
 * @brief CUDA buffers shared by the host-side computer player and simulation code.
 */
struct Tables {
	/// @brief Device copy of the current board.
	char* d_board = nullptr;
	/// @brief Device array of candidate move indices.
	int* d_allMove = nullptr;
	/// @brief Device storage for one board copy per playout.
	char* d_boards = nullptr;
	/// @brief Device storage for one shuffled move array per playout.
	int* d_allMoves = nullptr;
	/// @brief Device array containing the reward from each playout.
	float* d_results = nullptr;
};

/**
 * @brief Checks the most recent CUDA runtime error and terminates on failure.
 * @param msg Description printed when a CUDA error is detected.
 * @param line Optional source-code line number to include in the message.
 */
void checkCUDAError(const char* msg, int line = -1);

/**
 * @brief Runs a batch of Go playouts on the GPU and sums their rewards.
 * @param board Current flattened board contents.
 * @param N Internal board dimension, including the border.
 * @param color Color to move: 'X' for black or 'O' for white.
 * @param previousHash Hash of the preceding position used for Ko validation.
 * @param komi Komi used when scoring the simulated positions.
 * @param s Number of playouts to execute.
 * @param tables Allocated CUDA buffers used by the simulations.
 * @return Sum of the playout rewards (win = 1, draw = 0.5, loss = 0).
 */
float RunSimulations(const std::vector<char>& board,
					 const int& N,
					 const char& color,
					 const unsigned long long previousHash,
					 const float& komi,
					 const int& s,
					 Tables& tables);