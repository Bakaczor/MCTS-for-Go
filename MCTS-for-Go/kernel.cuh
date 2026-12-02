#pragma once

#include <thrust/device_ptr.h>

typedef unsigned int uint;
typedef unsigned long long size_t;

/**
 * @brief Arguments and device-buffer pointers passed to the CUDA simulation kernel.
 */
struct Data {
	/// @brief Device pointer to the current board.
	char* board;
	/// @brief Device pointer to the base candidate-move array.
	int* allMove;
	/// @brief Device storage for per-playout board copies.
	char* boards;
	/// @brief Device storage for per-playout move arrays.
	int* allMoves;
	/// @brief Device output array containing individual playout rewards.
	float* results;

	/// @brief Internal board dimension, including the border.
	int N;
	/// @brief Color to move at the start of each playout.
	char color;
	/// @brief Previous-position hash used for Ko validation.
	size_t previousHash;
	/// @brief Komi used when scoring a playout.
	float komi;
	/// @brief Number of playouts in the batch.
	int S;
};

/**
 * @brief Small xorshift pseudo-random number generator used by CUDA threads.
 */
struct xorshift128 {
	uint a, b, c;

	/** @brief Generates the next pseudo-random unsigned integer. */
	__device__ uint operator()() {
		uint t = a ^ (a << 11);
		a = b;
		b = c;
		c ^= (c >> 19) ^ t ^ (t >> 8);
		return c;
	}
};