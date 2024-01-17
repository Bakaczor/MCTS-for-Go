#pragma once

#include "thrust/device_ptr.h"

typedef unsigned long long size_t;

struct Data {
	char** boards;
	int N;
	int** availibles;
	int A;
	float* results;
	int S;

	char color;
	size_t previousHash;
	float komi;
};