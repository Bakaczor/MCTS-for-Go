#pragma once
#include <array>
#include <chrono>
#include <string>

#include "Goban.h"
#include "Player.h"

/**
 * @brief Reads game settings and creates the board and player instances.
 *
 * Command-line options configure the simulation count and computer move time.
 * Board size, handicap, komi, and player types are selected interactively.
 */
class Setup {
	public:
	/**
	 * @brief Initializes the application settings.
	 * @param argc Number of command-line arguments.
	 * @param argv Command-line argument values.
	 */
	Setup(int& argc, char* argv[]);
	/**
	 * @brief Creates a new board using the selected size, handicap, and komi.
	 * @return A newly initialized Go board.
	 */
	Goban GetNewBoard() const;
	/**
	 * @brief Selects the player who moves first.
	 * @return The black player when there is no handicap; otherwise, the white player.
	 */
	Player* GetFirstPlayer();
	/**
	 * @brief Advances to the other player.
	 * @return A pointer to the next player.
	 */
	Player* GetNextPlayer();

	private:
	/// @brief Selected playable board size (9, 13, or 19).
	int _boardSize;
	/// @brief Selected handicap value (0 or 2 through 9).
	int _handicap;
	/// @brief Selected komi value.
	float _komi;
	/// @brief Number of playouts performed in each simulation batch.
	int _s;
	/// @brief Time budget for a computer move.
	std::chrono::seconds _t;
	/// @brief Index of the player whose turn is currently selected.
	int _currentPlayer;
	/// @brief Owns the black player instance.
	std::unique_ptr<Player> _black;
	/// @brief Owns the white player instance.
	std::unique_ptr<Player> _white;
	/// @brief Non-owning player pointers ordered as black, then white.
	std::array<Player*, 2> _players;

	/** @brief Validates and stores a supported board size. */
	bool SetBoardSize(const int& size);
	/** @brief Validates and stores a supported handicap value. */
	bool SetHandicap(const int& handicap);
	/** @brief Validates and stores a supported komi value. */
	bool SetKomi(const float& komi);
	/**
	 * @brief Creates and stores a human or computer player.
	 * @param color Player color: 'X' for black or 'O' for white.
	 * @param type Player type: "human" or "computer".
	 * @return true if the player type is supported; otherwise, false.
	 */
	bool SetPlayer(const char& color, const std::string type);
	/**
	 * @brief Reads the supported -S and -T command-line options.
	 * @param argc Number of command-line arguments.
	 * @param argv Command-line argument values.
	 */
	void ReadArgs(int& argc, char* argv[]);
};