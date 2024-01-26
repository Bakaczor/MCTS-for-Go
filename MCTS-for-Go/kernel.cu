#include <cuda.h>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <thrust/random.h>
#include <thrust/shuffle.h>
#include <thrust/reduce.h>
#include <time.h>
#include <numeric>
#include <chrono>

#include "device.cuh"
#include "kernel.cuh"
#include "global.h"

constexpr int BLOCKSIZE = 32;

__device__ void shuffle(const int& n, int* data, xorshift128& rng) {
	for (int i = n - 1; i > 0; i--) {
		int j = rng() % (i + 1);
		int temp = data[i];
		data[i] = data[j];
		data[j] = temp;
	}
}

__global__ void Simulate(Data data, size_t time) {
	const int index = (blockIdx.x * blockDim.x) + threadIdx.x;
	if (index >= data.S) { return; }

	const int N = data.N;
	const int N2 = N * N;
	const int N252 = 2.5f * (N - 2) * (N - 2);
	const char color = data.color;

	xorshift128 rng;
	rng.a = time + index + 1;
	rng.b = time + 0.5 * index + 2;
	rng.c = time + 0.25 * index + 3;

	// === COPYING ===

	char* currentBoard = data.boards + index * N2;
	for (int i = 0; i < N2; i++) {
		currentBoard[i] = data.board[i];
	}
	int* allMoves = data.allMoves + index * N2;
	for (int i = 0; i < N2; i++) {
		allMoves[i] = data.allMove[i];
	}
	shuffle(N2, allMoves, rng);

	// ==================

	int lastMove = 0, lastlastMove = 0, moves = 0;
	char currentColor = color, otherColor = color == 'X' ? 'O' : 'X';
	size_t previousHash = data.previousHash;

	while ((lastMove != -1 || lastlastMove != -1) && moves < N252) {
		int move = -1;
		int it = 0;
		while (it != N2) {
			if (ValidateMove(allMoves[it], N, currentColor, currentBoard, previousHash)) {
				move = allMoves[it];
				MakeMove(move, N, currentColor, currentBoard);
				previousHash = d_jenkins_hash(currentBoard);
				shuffle(N2, allMoves, rng);
				break;
			}
			it++;
		}
		lastlastMove = lastMove;
		lastMove = move;
		moves++;
		char temp = currentColor;
		currentColor = otherColor;
		otherColor = temp;
	}

	float score = CalculateScore(N, currentBoard, data.komi);
	if (score < data.komi) {
		data.results[index] = 0.5f;
	} else if (color == 'X' && score > 0) {
		data.results[index] = 1.0f;
	} else if (color == 'O' && score < 0) {
		data.results[index] = 1.0f;
	} else {
		data.results[index] = 0.0f;
	}
}

void checkCUDAError(const char* msg, int line) {
	cudaError_t err = cudaGetLastError();
	if (cudaSuccess != err) {
		if (line >= 0) {
			fprintf(stderr, "Line %d: ", line);
		}
		fprintf(stderr, "Cuda error: %s: %s.\n", msg, cudaGetErrorString(err));
		exit(EXIT_FAILURE);
	}
}

float RunSimulations(const std::vector<char>& board,
					 const int& N,
					 const char& color,
					 const unsigned long long previousHash,
					 const float& komi,
					 const int& s,
					 Tables& tables) {
	Data data;
	data.N = N;
	data.color = color;
	data.previousHash = previousHash;
	data.komi = komi;
	data.S = s;

	const int N2 = data.N * data.N;
	std::vector<int> moves(N2);
	std::iota(moves.begin(), moves.end(), 0);

	// === COPYING ===

	data.board = tables.d_board;
	data.allMove = tables.d_allMove;
	data.boards = tables.d_boards;
	data.allMoves = tables.d_allMoves;
	data.results = tables.d_results;

	cudaMemcpy(tables.d_board, board.data(), N2 * sizeof(char), cudaMemcpyHostToDevice);
	checkCUDAError("cudaMemcpy d_board failed!", __LINE__);
	cudaMemcpy(tables.d_allMove, moves.data(), N2 * sizeof(int), cudaMemcpyHostToDevice);
	checkCUDAError("cudaMemcpy d_allMove failed!", __LINE__);

	cudaDeviceSynchronize();

	// ==================

	const dim3 threadsPerBlock(BLOCKSIZE);
	const int bpg = (s + 1) / BLOCKSIZE;
	const dim3 blocksPerGrid = bpg == 0 ? BLOCKSIZE : bpg;

	Simulate <<< blocksPerGrid, threadsPerBlock >>> (data, time(NULL));
	cudaDeviceSynchronize();
	checkCUDAError("Simulate failed!", __LINE__);

	auto res = thrust::device_pointer_cast(tables.d_results);
	return thrust::reduce(res, res + s, 0.0f, thrust::plus<float>());
}
