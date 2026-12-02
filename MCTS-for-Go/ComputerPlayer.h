#pragma once
#include <chrono>

#include "Player.h"
#include "global.h"

namespace ch = std::chrono;

/**
 * @brief A computer-controlled Go player that selects moves using MCTS.
 *
 * The search is limited by a time budget and evaluates positions through
 * batches of random playouts. The current implementation selects the CUDA path
 * through a compile-time constant in ComputerPlayer.cpp.
 */
class ComputerPlayer : public Player {
	public:
	/**
	 * @brief Initializes the computer player and its CUDA buffers when enabled.
	 * @param color Player color: 'X' for black or 'O' for white.
	 * @param s Number of playouts in each simulation batch.
	 * @param t Time budget for choosing a move.
	 * @param N Internal board dimension, including the border.
	 */
	ComputerPlayer(char color, int s, ch::seconds t, int N);
	/**
	 * @brief Searches for and returns the computer player's next move.
	 * @param goban Current game position.
	 * @return The selected move as a flattened board index, or -1 to pass.
	 */
	int GetNextMove(const Goban& goban) override;
	private:
	/// @brief Number of playouts in each simulation batch.
	int S;
	/// @brief Maximum search duration, stored as a chrono duration.
	ch::nanoseconds T;
	/// @brief Recent simulation-batch durations, in milliseconds.
	std::vector<long long> _simulation;
	/// @brief CUDA device buffers used by the GPU simulation path.
	Tables _tables;
	/** @brief Releases the CUDA buffers allocated by this player. */
	~ComputerPlayer();
};