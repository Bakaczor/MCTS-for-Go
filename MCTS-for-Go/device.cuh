#pragma once

#include <cuda_runtime.h>
#include <thrust/device_vector.h>
#include <thrust/pair.h>

typedef unsigned long long size_t;

constexpr int FULL = 441;
constexpr int MAX = 361;

__device__ size_t d_jenkins_hash(const char* key);
__device__ void neighbours(const int& k, const int& N, int* neighbours);
__device__ void diagonal_neighbours(const int& k, const int& N, int* neighbours);

__device__  bool IsEyeish(const int& k, const int& N, const char& color, const char* board);
__device__ bool IsEye(const int& k, const int& N, const char& color, const char* board);
__device__ bool ValidateMove(const int& k, const int& N, const char& color, const char* board, size_t previousHash);

__device__ bool FloodFillForElimination(const int& k, const int& N, char* board);
__device__ thrust::pair<char, int> FloodFillForScore(const int& k, const int& N, char* board);
__device__ void MakeMove(const int& k, const int& N, const char& color, char* board);

__device__ float CalculateScore(const int& N, char* board, const float& komi);


struct CharVector {
	char data[FULL] = { 0 };
	int size = 0;

	__device__ void fill(const int& n, const char* board) {
		for (int i = 0; i < n; i++) {
			data[i] = board[i];
		}
		size = n;
	}
};

 struct IntVector {
	int data[MAX] = { 0 };
	int idx = 0;

	__device__ int size() {
		return idx;
	}

	__device__ void push_back(int a) {
		data[idx] = a;
		idx += 1;
	}
};

 struct IntStack {
	int data[MAX] = { 0 };
	int idx = 0;

	__device__ bool empty() const {
		return idx == 0;
	}

	__device__ void push(int a) {
		data[idx] = a;
		idx += 1;
	}

	__device__ int pop() {
		idx -= 1;
		return data[idx];
	}
};