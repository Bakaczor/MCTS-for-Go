#pragma once

#include <vector>

float RunSimulations(const std::vector<char>& board,
					 const std::vector<int>& availible,
					 const char& color,
					 const unsigned long long previousHash,
					 const float& komi,
					 const int& s);