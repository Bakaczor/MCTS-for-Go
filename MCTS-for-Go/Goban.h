#pragma once
#include <vector>

/**
 * @brief Stores a Go board and implements the game's move and scoring logic.
 *
 * The board is stored as a flattened character array. The internal dimensions
 * include an outer border around the playable area.
 */
class Goban {
	public:
	/// @brief Internal board dimension, including the outer border.
	int N;
	/// @brief Flattened board cells ('X' for black, 'O' for white, '.' for empty).
	std::vector<char> Board;
	/// @brief Hash of the preceding position, used for Ko validation.
	std::size_t PreviousHash;
	/// @brief Number of moves played on the board.
	int Moves;
	/// @brief Last move index, or -1 when the last move was a pass.
	int LastMove;
	/// @brief Komi value added to white's score.
	float Komi;

	/**
	 * @brief Constructs a board-state base with the supplied dimensions and metadata.
	 * @param n Internal board dimension, including the border.
	 * @param hash Previous-position hash used for Ko validation.
	 * @param komi Komi value.
	 */
	Goban(int n, std::size_t hash, float komi);
	/**
	 * @brief Creates an initialized board with the requested game settings.
	 * @param boardSize Playable board size (9, 13, or 19).
	 * @param handicap Handicap value.
	 * @param komi Komi value.
	 */
	Goban(int boardSize, int handicap, float komi);
	/**
	 * @brief Validates and applies a move or pass.
	 * @param color Player color: 'X' for black or 'O' for white.
	 * @param k Flattened board index, or -1 to pass.
	 * @return true if the move or pass is accepted; otherwise, false.
	 */
	bool TryMakeMove(const char& color, const int& k);
	/** @brief Prints the current board to the console. */
	void PrintBoard() const;
	/**
	 * @brief Calculates the score from the black player's perspective.
	 * @param board Board contents to evaluate. The supplied vector is modified
	 *              while connected empty regions are traversed.
	 * @return Black's score minus white's score and komi; positive values favor black.
	 */
	float CalculateScore(std::vector<char>& board) const;
	/**
	 * @brief Counts neutral empty points (dame) on the current board.
	 * @return Number of dame points found.
	 */
	int CheckDame() const;

	protected:
	/**
	 * @brief Checks whether a move satisfies the implemented move restrictions.
	 * @param color Player color.
	 * @param k Flattened board index.
	 * @param board Board position to inspect.
	 * @param previousHash Previous-position hash used for the Ko check.
	 * @return true when the move is valid; otherwise, false.
	 */
	bool ValidateMove(const char& color, const int& k, const std::vector<char>& board, std::size_t previousHash);
	/**
	 * @brief Places a stone and removes opposing groups without liberties.
	 * @param color Player color.
	 * @param k Flattened board index.
	 * @param board Board to modify.
	 */
	void MakeMove(const char& color, const int& k, std::vector<char>& board);
	/**
	 * @brief Finds the group containing a position and removes it if it has no liberties.
	 * @param k Starting board index.
	 * @param board Board to inspect and potentially modify.
	 * @return true if the group was removed; otherwise, false.
	 */
	bool FloodFillForElimination(const int& k, std::vector<char>& board) const;
	/**
	 * @brief Finds the owner and size of a connected empty region.
	 * @param k Starting board index in an empty region.
	 * @param board Board to inspect and mark during traversal.
	 * @return A pair containing the bordering color and region size; neutral regions return zero values.
	 */
	std::pair<char, int> FloodFillForScore(const int& k, std::vector<char>& board) const;

	private:
	/** @brief Places handicap stones for the selected board size. */
	void SetHandicaps(const int& boardSize, const int& handicap);
	/** @brief Checks the orthogonal-neighbour condition used by the eye test. */
	bool IsEyeish(const int& k, const char& color, const std::vector<char>& board) const;
	/** @brief Checks whether a position is considered an eye for a color. */
	bool IsEye(const int& k, const char& color, const std::vector<char>& board) const;
};