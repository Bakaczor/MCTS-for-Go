#pragma once

#include <cuda_runtime.h>
#include <thrust/device_vector.h>
#include <thrust/pair.h>

/** @brief Unsigned integer type used for device-side position hashes. */
typedef unsigned long long size_t;

/** @brief Capacity for a padded 21-by-21 board buffer. */
constexpr int FULL = 441;
/** @brief Capacity for move and stack buffers on a 19-by-19 playable board. */
constexpr int MAX = 361;

/**
 * @brief Computes the device-side Jenkins hash of a null-terminated character sequence.
 * @param key Input character sequence.
 * @return The computed hash value.
 */
__device__ size_t d_jenkins_hash(const char* key);
/**
 * @brief Writes up to four orthogonal neighbour indices to the supplied array.
 * @param k Flattened board index.
 * @param N Board dimension.
 * @param neighbours Output array with room for four indices.
 */
__device__ void neighbours(const int& k, const int& N, int* neighbours);
/**
 * @brief Writes up to four diagonal neighbour indices to the supplied array.
 * @param k Flattened board index.
 * @param N Board dimension.
 * @param neighbours Output array with room for four indices.
 */
__device__ void diagonal_neighbours(const int& k, const int& N, int* neighbours);

/**
 * @brief Checks whether a position satisfies the basic eye-neighbour condition.
 * @param k Flattened board index.
 * @param N Board dimension.
 * @param color Stone color being checked.
 * @param board Board contents.
 * @return true when the orthogonal neighbours satisfy the condition.
 */
__device__  bool IsEyeish(const int& k, const int& N, const char& color, const char* board);
/**
 * @brief Checks whether a position is treated as an eye for the given color.
 * @param k Flattened board index.
 * @param N Board dimension.
 * @param color Stone color being checked.
 * @param board Board contents.
 * @return true when the position passes the implemented eye test.
 */
__device__ bool IsEye(const int& k, const int& N, const char& color, const char* board);
/**
 * @brief Checks occupancy, eye, Ko, and suicide restrictions for a move.
 * @param k Candidate move index.
 * @param N Board dimension.
 * @param color Player color.
 * @param board Current board contents.
 * @param previousHash Hash of the preceding position.
 * @return true when the move is valid; otherwise, false.
 */
__device__ bool ValidateMove(const int& k, const int& N, const char& color, const char* board, size_t previousHash);

/**
 * @brief Removes a connected group when it has no liberties.
 * @param k Starting board index.
 * @param N Board dimension.
 * @param board Board to inspect and potentially modify.
 * @return true if the group was removed; otherwise, false.
 */
__device__ bool FloodFillForElimination(const int& k, const int& N, char* board);
/**
 * @brief Determines the color owning a connected empty region and its size.
 * @param k Starting board index in an empty region.
 * @param N Board dimension.
 * @param board Board to inspect and mark during traversal.
 * @return Pair containing the bordering color and region size; neutral regions return zero values.
 */
__device__ thrust::pair<char, int> FloodFillForScore(const int& k, const int& N, char* board);
/**
 * @brief Places a stone and removes opposing groups without liberties.
 * @param k Move index.
 * @param N Board dimension.
 * @param color Player color.
 * @param board Board to modify.
 */
__device__ void MakeMove(const int& k, const int& N, const char& color, char* board);

/**
 * @brief Calculates the board score from the black player's perspective.
 * @param N Board dimension.
 * @param board Board to evaluate; empty regions are marked during traversal.
 * @param komi Komi applied to white's score.
 * @return Black's score minus white's score and komi.
 */
__device__ float CalculateScore(const int& N, char* board, const float& komi);


/**
 * @brief Fixed-capacity character buffer for use inside CUDA device code.
 */
struct CharVector {
	char data[FULL] = { 0 };
	int size = 0;

	/**
	 * @brief Copies n characters from a source board into this buffer.
	 * @param n Number of characters to copy.
	 * @param board Source board data.
	 */
	__device__ void fill(const int& n, const char* board) {
		for (int i = 0; i < n; i++) {
			data[i] = board[i];
		}
		size = n;
	}
};

/**
 * @brief Fixed-capacity integer buffer for device-side position lists.
 */
 struct IntVector {
	int data[MAX] = { 0 };
	int idx = 0;

	/**
	 * @brief Gets the number of stored elements.
	 * @return Number of elements currently stored.
	 */
	__device__ int size() {
		return idx;
	}

	/**
	 * @brief Appends an integer to the buffer.
	 * @param a Value to append.
	 */
	__device__ void push_back(int a) {
		data[idx] = a;
		idx += 1;
	}
};

/**
 * @brief Fixed-capacity LIFO stack for device-side traversal algorithms.
 */
 struct IntStack {
	int data[MAX] = { 0 };
	int idx = 0;

	/**
	 * @brief Checks whether the stack is empty.
	 * @return true if no elements are stored; otherwise, false.
	 */
	__device__ bool empty() const {
		return idx == 0;
	}

	/**
	 * @brief Pushes an integer onto the stack.
	 * @param a Value to push.
	 */
	__device__ void push(int a) {
		data[idx] = a;
		idx += 1;
	}

	/**
	 * @brief Removes and returns the top integer.
	 * @return Value previously at the top of the stack.
	 */
	__device__ int pop() {
		idx -= 1;
		return data[idx];
	}
};