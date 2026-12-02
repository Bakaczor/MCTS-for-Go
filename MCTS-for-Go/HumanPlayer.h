#pragma once

#include "Player.h"

/**
 * @brief A human-controlled Go player that reads moves from standard input.
 */
class HumanPlayer : public Player {
	public:
	/**
	 * @brief Creates a human player with the specified color.
	 * @param color Player color: 'X' for black or 'O' for white.
	 */
	HumanPlayer(char color);
	/**
	 * @brief Reads a coordinate or the pass command from standard input.
	 * @param goban Current game position.
	 * @return The entered move as a flattened board index, or -1 to pass.
	 */
	int GetNextMove(const Goban& goban) override;
};