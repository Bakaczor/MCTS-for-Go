#pragma once

#include <thrust/device_ptr.h>

typedef unsigned int uint;
typedef unsigned long long size_t;

struct Data {
	char* boards;
	float* results;
	int* allMoves;

	int N;
	char color;
	size_t previousHash;
	float komi;
	int S;
};

struct xorshift128 {
	uint a, b, c;

	__device__ uint operator()() {
		uint t = a ^ (a << 11);
		a = b;
		b = c;
		c ^= (c >> 19) ^ t ^ (t >> 8);
		return c;
	}
};