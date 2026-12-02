#pragma once
#include <iostream>

#include "Goban.h"

/**
 * @brief Abstract base class for human and computer Go players.
 */
class Player {
	public:
	/// @brief Player color: 'X' for black or 'O' for white.
	char Color;
	/// @brief Number of moves made by this player.
	int Moves;
	/// @brief Last move index, or -1 when the player passed.
	int LastMove;
	/// @brief Indicates whether this player is controlled by a human.
	bool IsReal;

	/** @brief Initializes the player with default state values. */
	Player(): Color(0), Moves(0), LastMove(-1), IsReal(false) {}
	/** @brief Virtual destructor for polymorphic player instances. */
	virtual ~Player() {};
	/**
	 * @brief Requests the player's next move.
	 * @param goban Current game position.
	 * @return A flattened board index, or -1 to pass.
	 */
	virtual int GetNextMove(const Goban& goban) = 0;
};