#pragma once
#include <random>

#include "Goban.h"
#include "global.h"

/**
 * @brief A node in the Monte Carlo Tree Search tree.
 *
 * Each state represents a Go position and stores its expanded children,
 * unexpanded legal moves, and accumulated simulation results.
 */
class State : public Goban {
	bool TryMakeMove(const char& color, const int& k) = delete;
	void PrintBoard() const = delete;

	public:
	/**
	 * @brief Creates a search node for a board position.
	 * @param board Flattened board contents.
	 * @param N Internal board dimension, including the border.
	 * @param hash Hash of the preceding position used for Ko validation.
	 * @param komi Komi applied when scoring the position.
	 * @param color Color to move: 'X' for black or 'O' for white.
	 * @param move Move that led to this state, represented by a board index.
	 * @param parent Parent node, or nullptr for the root.
	 */
	State(std::vector<char> board, int N, std::size_t hash, float komi, char color, int move, State* parent);
	/**
	 * @brief Traverses the tree using the child-selection score until a node
	 *        with an unexpanded move or no children is reached.
	 * @return The selected node.
	 */
	State* SelectLeaf();
	/**
	 * @brief Gets the number of legal moves that have not been expanded.
	 * @return The number of unexpanded legal moves.
	 */
	int GetUndiscovered();
	/**
	 * @brief Selects the child with the highest UCB-style selection score.
	 * @return A pointer to the best child.
	 * @pre The node has at least one child.
	 */
	State* GetBestChild();
	/**
	 * @brief Expands one unexpanded legal move.
	 * @return The newly created child, or this node if no moves remain.
	 */
	State* GetNewChild();
	/**
	 * @brief Runs random playouts on the CPU and accumulates their results.
	 * @param s Number of playouts to execute.
	 */
	void SimulateCPU(const int& s);
	/**
	 * @brief Runs random playouts on the GPU and accumulates their results.
	 * @param s Number of playouts to execute.
	 * @param tables Device buffers used by the CUDA implementation.
	 */
	void SimulateGPU(const int& s, Tables& tables);
	/**
	 * @brief Propagates this node's simulation statistics to its ancestors.
	 */
	void Backpropagate();
	/**
	 * @brief Gets the move stored in the best child of this node.
	 * @return The selected move as a flattened board index.
	 */
	int ReturnBestMove();

	private:
	/// @brief Accumulated simulation reward for this node.
	float _wins;
	/// @brief Number of simulations accumulated by this node.
	int _visited;
	/// @brief Move that led from the parent to this node.
	int _move;
	/// @brief Color to move in the position represented by this node.
	char _color;
	/// @brief Pointer to the parent node, or nullptr for the root.
	State* _parent;
	/// @brief Legal moves that have not yet been expanded into child nodes.
	std::vector<int> _availibleMoves;
	/// @brief Child nodes created by expanding moves.
	std::vector<State> _children;
	/// @brief Random-number engine used to shuffle candidate moves.
	std::mt19937 _randomEngine;
};