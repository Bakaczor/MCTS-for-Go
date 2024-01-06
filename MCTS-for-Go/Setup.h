#pragma once
#include <array>
#include <chrono>
#include <string>

#include "Goban.h"
#include "Player.h"

class Setup {
	public:
	Setup(int& argc, char* argv[]);
	Goban GetNewBoard() const;
	Player* GetFirstPlayer();
	Player* GetNextPlayer();

	private:
	int _boardSize;
	int _handicap;
	float _komi;
	int _s;
	std::chrono::seconds _t;
	int _currentPlayer;
	std::unique_ptr<Player> _black;
	std::unique_ptr<Player> _white;
	std::array<Player*, 2> _players;

	bool SetBoardSize(const int& size);
	bool SetHandicap(const int& handicap);
	bool SetKomi(const float& komi);
	bool SetPlayer(const char& color, const std::string type);
	void ReadArgs(int& argc, char* argv[]);
};