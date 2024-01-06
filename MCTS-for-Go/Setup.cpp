#pragma once
#include <iostream>
#include <cmath>

#include "Setup.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"

Setup::Setup(int& argc, char* argv[]): _s(1), _t(std::chrono::seconds(15)) {
	_black = std::unique_ptr<Player>(nullptr);
	_white = std::unique_ptr<Player>(nullptr);
	_players = { nullptr, nullptr };
	// TODO: read in S i T from console
	std::cout << "[Availible board sizes]: 9, 13, 19" << std::endl;
	std::cout << "[Availible handicap numbers]: 0 (black starts), 2-9 (white starts)" << std::endl;
	std::cout << "[Availible komi values]: 5.5, 6.5" << std::endl;
	std::cout << "[Availible player types]: human, computer" << std::endl;
	while (true) {
		std::cout << "Set board size: ";
		int size;
		std::cin >> size;
		if (SetBoardSize(size)) {
			break;
		}
	}
	while (true) {
		std::cout << "Set handicap numbers: ";
		int handicap;
		std::cin >> handicap;
		if (SetHandicap(handicap)) {
			break;
		}
	}
	while (true) {
		std::cout << "Set komi values: ";
		float komi;
		std::cin >> komi;
		if (SetKomi(komi)) {
			break;
		}
	}
	while (true) {
		std::cout << "Set black player: ";
		std::string type;
		std::cin >> type;
		if (SetPlayer('X', type)) {
			break;
		}
	}
	while (true) {
		std::cout << "Set white player: ";
		std::string type;
		std::cin >> type;
		if (SetPlayer('O', type)) {
			break;
		}
	}
}

Goban Setup::GetNewBoard() const {
	return Goban(_boardSize, _handicap, _komi);
}

Player* Setup::GetFirstPlayer() {
	if (_handicap == 0) {
		_currentPlayer = 0;
		return _players[_currentPlayer];
	} else {
		_currentPlayer = 1;
		return _players[_currentPlayer];
	}
}

Player* Setup::GetNextPlayer() {
	_currentPlayer = (_currentPlayer + 1) % 2;
	return _players[_currentPlayer];
}

bool Setup::SetBoardSize(const int& size) {
	if (size == 9 || size == 13 || size == 19) {
		_boardSize = size;
		return true;
	} else {
		std::cout << "Invalid board size." << std::endl;
		return false;
	}
}

bool Setup::SetHandicap(const int& handicap) {
	if (handicap == 0 || (handicap >= 2 && handicap <= 9)) {
		_handicap = handicap;
		return true;
	} else {
		std::cout << "Invalid handicap number." << std::endl;
		return false;
	}
}

bool Setup::SetKomi(const float& komi) {
	if (std::abs(komi - 5.5f) < 1e-9f || std::abs(komi - 6.5f) < 1e-9f) {
		_komi = komi;
		return true;
	} else {
		std::cout << "Invalid komi value." << std::endl;
		return false;
	}
}

bool Setup::SetPlayer(const char& color, const std::string type) {
	if (type == "human" || type == "computer") {
		if (type == "human") {
			if (color == 'X') {
				_black = std::unique_ptr<Player>(new HumanPlayer(color));
				_players[0] = _black.get();
			} else {
				_white = std::unique_ptr<Player>(new HumanPlayer(color));
				_players[1] = _white.get();
			}
		} else {
			if (color == 'X') {
				_black = std::unique_ptr<Player>(new ComputerPlayer(color, _s, _t));
				_players[0] = _black.get();
			} else {
				_white = std::unique_ptr<Player>(new ComputerPlayer(color, _s, _t));
				_players[1] = _white.get();
			}
		}
		return true;
	} else {
		std::cout << "Invalid player type." << std::endl;
		return false;
	}
}
