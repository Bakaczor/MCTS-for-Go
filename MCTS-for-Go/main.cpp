#include <iostream>
#include <cstdio>
#include <Windows.h>

#include "Setup.h"

int main(int argc, char* argv[]) {
	SetConsoleOutputCP(CP_UTF8);
	//setvbuf(stdout, nullptr, _IONBF, 0);
	Setup setup(argc, argv);
	Goban board = setup.GetNewBoard();
	board.PrintBoard();
}