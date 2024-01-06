#pragma once

#include <array>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>

inline std::size_t jenkins_hash(const char* key) {
    std::size_t hash = 0;
    while (*key) {
        hash += *key++;
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return hash;
}

inline std::optional<int> ij2k(const int& i, const int& j, const int& N) {
    if (i < 0 || j < 0 || i >= N || j >= N) {
        return std::nullopt;
    } else {
        return i * N + j;
    }
}

inline std::optional<std::pair<int, int>> k2ij(const int& k, const int& N) {
    if (k < 0 || k >= N * N) {
        return std::nullopt;
    } else {
        return std::make_pair(k / N, k % N);
    }
}

inline std::vector<int> neighbours(const int& k, const int& N) {
    std::vector<int> neighbours;
    const int N2 = N * N;
    const int left = k - 1;
    const int right = k + 1;
    const int up = k - N;
    const int down = k + N;
    if (left > 0) {
        neighbours.push_back(left);
    }
    if (right < N2) {
        neighbours.push_back(right);
    }
    if (up > 0) {
        neighbours.push_back(up);
    }
    if (down < N2) {
        neighbours.push_back(down);
    }
    return neighbours;
}

inline std::optional<int> coord2k(const std::string& coord, const int& N) {
    constexpr std::array<char, 19> alphabet = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J',
        'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S' 
    };

    int i, j, len = coord.length() - 1;

    std::string number = coord.substr(1, len);
    i = std::stoi(number);
    i = N - 1 - i;

    auto it = std::ranges::find(alphabet, coord[0]);
    if (it != alphabet.end()) {
        j = std::distance(alphabet.begin(), it) + 1;
    } else {
        return std::nullopt;
    }

    if (i < 1 || j < 1 || i > 19 || j > 19) {
        return std::nullopt;
    } else {
        return ij2k(i, j, N);
    }
}