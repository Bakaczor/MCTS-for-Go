#include <numeric>
#include <cuda_runtime.h>

#include "ComputerPlayer.h"
#include "State.h"
#include "Utility.h"

// Turn off if you want to run the simulations on CPU
constexpr bool GPU = true;

constexpr int SAMPLE = 500;

ComputerPlayer::ComputerPlayer(char color, int s, ch::seconds t, int N): Player(), S(s), T(t) {
	if (GPU) { 
		cudaSetDevice(0);
		const int N2 = N * N;

		_tables.d_board = nullptr;
		cudaMalloc(reinterpret_cast<void**>(&_tables.d_board), N2 * sizeof(char));
		checkCUDAError("cudaMalloc d_board failed!", __LINE__);
		_tables.d_allMove = nullptr;
		cudaMalloc(reinterpret_cast<void**>(&_tables.d_allMove), N2 * sizeof(int));
		checkCUDAError("cudaMalloc d_allMove failed!", __LINE__);
		_tables.d_boards = nullptr;
		cudaMalloc(reinterpret_cast<void**>(&_tables.d_boards), s * N2 * sizeof(char));
		checkCUDAError("cudaMalloc d_boards failed!", __LINE__);
		_tables.d_allMoves = nullptr;
		cudaMalloc(reinterpret_cast<void**>(&_tables.d_allMoves), s * N2 * sizeof(int));
		checkCUDAError("cudaMalloc d_allMoves failed!", __LINE__);
		_tables.d_results = nullptr;
		cudaMalloc(reinterpret_cast<void**>(&_tables.d_results), s * sizeof(float));
		checkCUDAError("cudaMalloc d_results failed!", __LINE__);
	}
	Color = color;
	IsReal = false;
}

ComputerPlayer::~ComputerPlayer() {
	if (GPU) { 
		cudaFree(_tables.d_board);
		checkCUDAError("cudaFree d_board failed!", __LINE__);
		cudaFree(_tables.d_allMove);
		checkCUDAError("cudaFree allMove failed!", __LINE__);
		cudaFree(_tables.d_boards);
		checkCUDAError("cudaFree boards failed!", __LINE__);
		cudaFree(_tables.d_allMoves);
		checkCUDAError("cudaFree allMoves failed!", __LINE__);
		cudaFree(_tables.d_results);
		checkCUDAError("cudaFree results failed!", __LINE__);

		cudaDeviceReset();
	}
}

int ComputerPlayer::GetNextMove(const Goban& goban) {
	if (_simulation.size() > 0) {
		float sum = std::reduce(_simulation.begin(), _simulation.end(), 0.0f, std::plus<float>());
		std::cout << "Average simulation: " << sum / _simulation.size() << "ms" << std::endl;
	}
	if (Color == 'X') {
		std::cout << "[Black]: ";
	} else {
		std::cout << "[White]: ";
	}
	const int N2 = (goban.N - 2) * (goban.N - 2);
	// the opponent has passed or it is late game
	if (goban.LastMove == -1 || Moves > N2) {
		std::vector<char> board(goban.Board);
		float score = goban.CalculateScore(board);

		//  the opponent has passed and current player is winning
		if (goban.LastMove == -1 && ((Color == 'X' && score > 0) || (Color == 'O' && score < 0))) {
			std::cout << "pass";
			return -1;
		}
		// it is late game and difference between players is bigger than dame
		if (std::abs(score) > goban.CheckDame()) {
			std::cout << "pass";
			return -1;
		}
	}
	State root(goban.Board, goban.N, goban.PreviousHash, goban.Komi, Color, -1, nullptr);
	// there are no possible moves at root stage
	if (root.GetUndiscovered() == 0) {
		std::cout << "pass";
		return -1;
	}
	ch::steady_clock clock;
	auto start = clock.now();
	auto end = start;
	while ((end - start).count() < T.count()) {
		State* leaf = root.SelectLeaf();
		State* newChild = leaf->GetNewChild();
		auto start2 = ch::high_resolution_clock::now();
		if (GPU) {
			newChild->SimulateGPU(S, _tables);
		} else {
			newChild->SimulateCPU(S);
		}
		auto end2 = ch::high_resolution_clock::now();
		auto duration = ch::duration_cast<std::chrono::milliseconds>(end2 - start2);
		if (_simulation.size() >= SAMPLE) {
			_simulation.erase(_simulation.begin());
		}
		_simulation.push_back(duration.count());
		newChild->Backpropagate();
		end = clock.now();
	}
	int k = root.ReturnBestMove();
	std::optional<std::string> s = k2coord(k, goban.N);
	if (s.has_value()) {
		std::cout << s.value();
	}
	return k;
}