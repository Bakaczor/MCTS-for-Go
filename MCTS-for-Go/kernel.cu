#include <cuda.h>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>

#include <thrust/random.h>
#include <thrust/shuffle.h>
#include <thrust/reduce.h>

#include "device.cuh"
#include "kernel.cuh"
#include "global.h"

constexpr int BLOCKSIZE = 64;

void checkCUDAError(const char* msg, int line = -1) {
	cudaError_t err = cudaGetLastError();
	if (cudaSuccess != err) {
		if (line >= 0) {
			fprintf(stderr, "Line %d: ", line);
		}
		fprintf(stderr, "Cuda error: %s: %s.\n", msg, cudaGetErrorString(err));
		exit(EXIT_FAILURE);
	}
}


__global__ void Simulate(Data data) {
	const int index = (blockIdx.x * blockDim.x) + threadIdx.x;
	thrust::default_random_engine rng;

	int lastMove = 0, lastlastMove = 0, moves = 0;
	char currentColor = data.color, otherColor = data.color == 'X' ? 'O' : 'X';
	size_t previousHash = data.previousHash;

	const int N252 = 2.5f * (data.N - 2) * (data.N - 2);
	while ((lastMove != -1 || lastlastMove != -1) && moves < N252) {
		// can't use thrust::device_vector inside kernel, refactor required
		/*int move = -1;
		int i = 0;
		while (i != data.A) {
			if (ValidateMove(currentColor, data.availibles[index][i], currentBoard, previousHash)) {
				move = data.availibles[index][i];
				MakeMove(currentColor, move, currentBoard);
				previousHash = jenkins_hash(currentBoard.data().get());
				currentAvailible.erase(it);
				thrust::shuffle(currentAvailible.begin(), currentAvailible.end(), rng);
				break;
			}
			it++;
		}
		lastlastMove = lastMove;
		lastMove = move;
		moves++;
		thrust::swap(currentColor, otherColor);*/
	}

	/*float score = CalculateScore(currentBoard, data.komi);
	if (score < data.komi) {
		data.results[index] = 0.5f;
	} else if (data.color = 'X' && score > 0) {
		data.results[index] = 1.0f;
	} else if (data.color = 'O' && score < 0) {
		data.results[index] = 1.0f;
	} else {
		data.results[index] = 0.0f;
	}*/
}

float RunSimulations(const std::vector<char>& board,
					 const std::vector<int>& availible,
					 const char& color,
					 const unsigned long long previousHash,
					 const float& komi,
					 const int& s) {

	//cudaMalloc(reinterpret_cast<void**>(&tabs.d_newVel), N * sizeof(glm::vec2));
	//checkCUDAError("cudaMalloc d_newVel failed!", __LINE__);
	//cudaDeviceSynchronize();

	// need to use cuda malloc and cuda memcopy unfortunately

	Data data;
	//data.board = d_board.data();
	data.N = board.size();
	//data.availible = d_availible.data();
	data.A = availible.size();
	//data.results = d_results.data();
	data.S = s;
	data.color = color;
	data.previousHash = previousHash;
	data.komi = komi;

	const dim3 threadsPerBlock(BLOCKSIZE);
	const dim3 blocksPerGrid((s + 1) / BLOCKSIZE);

	Simulate <<< blocksPerGrid, threadsPerBlock >>> (data);
	cudaDeviceSynchronize();

	//return thrust::reduce(d_results.begin(), d_results.end(), 0.0f, thrust::plus<float>());
}
