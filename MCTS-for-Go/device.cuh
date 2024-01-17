#pragma once

#include "cuda_runtime.h"
#pragma once

#include <thrust/device_vector.h>
#include <thrust/pair.h>

typedef unsigned long long size_t;

__device__ size_t jenkins_hash(const char* key);
__device__ thrust::device_vector<int> neighbours(const int& k, const int& N);
__device__ thrust::device_vector<int> diagonal_neighbours(const int& k, const int& N);

__device__  bool IsEyeish(const int& k, const char& color, const  thrust::device_vector<char>& board);
__device__  bool IsEye(const int& k, const char& color, const  thrust::device_vector<char>& board);
__device__ bool ValidateMove(const char& color, const int& k, const thrust::device_vector<char>& board, size_t previousHash);

__device__ bool FloodFillForElimination(const int& k, thrust::device_vector<char>& board);
__device__ thrust::pair<char, int> FloodFillForScore(const int& k, thrust::device_vector<char>& board);
__device__ void MakeMove(const char& color, const int& k, thrust::device_vector<char>& board);

__device__ float CalculateScore(thrust::device_vector<char>& board, float komi);

