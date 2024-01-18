#include <device_launch_parameters.h>

#include "device.cuh"

constexpr int NUM = 4;

__device__ size_t d_jenkins_hash(const char* key) {
    size_t hash = 0;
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

__device__ void neighbours(const int& k, const int& N, int* neighbours) {
    const int N2 = N * N;
    const int left = k - 1;
    const int right = k + 1;
    const int up = k - N;
    const int down = k + N;
    if (left > 0) {
        neighbours[0] = left;
    }
    if (right < N2) {
        neighbours[1] = right;
    }
    if (up > 0) {
        neighbours[2] = up;
    }
    if (down < N2) {
        neighbours[3] = down;
    }
}

__device__ void diagonal_neighbours(const int& k, const int& N, int* neighbours) {
    const int N2 = N * N;
    const int nw = k - N - 1;
    const int ne = k - N + 1;
    const int sw = k + N - 1;
    const int se = k + N + 1;
    if (nw > 0) {
        neighbours[0] = nw;
    }
    if (sw < N2) {
        neighbours[1] = sw;
    }
    if (ne > 0) {
        neighbours[2] = ne;
    }
    if (se < N2) {
        neighbours[3] = se;
    }
}

__device__ bool IsEyeish(const int& k, const int& N, const char& color, const char* board) {
    bool flag = true;
    int neighs[NUM] = { -1, -1, -1, -1 };
    neighbours(k, N, neighs);
    for (int i = 0; i < NUM; i++) {
        if (neighs[i] == -1) { continue; }
        if (!(board[neighs[i]] == color || board[neighs[i]] == ' ')) {
            flag = false;
            break;
        }
    }
    return flag;
}

__device__ bool IsEye(const int& k, const int& N, const char& color, const char* board) {
    if (!IsEyeish(k, N, color, board)) { return false; }
    bool flag = true;
    int notColor = 0;
    int neighs[NUM] = { -1, -1, -1, -1 };
    diagonal_neighbours(k, N, neighs);
    for (int i = 0; i < NUM; i++) {
        if (neighs[i] == -1) { continue; }
        if (!(board[neighs[i]] == color || board[neighs[i]] == ' ')) {
            notColor++;
        }
        if (notColor > 1) {
            flag = false;
            break;
        }
    }
    return flag;
}

__device__ bool ValidateMove(const int& k, const int& N, const char& color, const char* board, size_t previousHash) {
    // check if occupied
    if (board[k] != '.') {
        return false;
    }

    // check if eye
    if (IsEye(k, N, color, board)) {
        return false;
    }

    // check Ko rule
    CharVector copy;
    copy.fill(N * N, board);
    MakeMove(k, N, color, copy.data);
    size_t hash = d_jenkins_hash(copy.data);
    if (hash == previousHash) {
        return false;
    }

    // check suicides
    for (int i = 0; i < copy.size; i++) {
        if (copy.data[i] == color) {
            bool suicide = FloodFillForElimination(i, N, copy.data);
            if (suicide) {
                return false;
            }
        }
    }

    return true;
}

__device__ bool FloodFillForElimination(const int& k, const int& N, char* board) {
    CharVector filled;
    filled.fill(N * N, board);
    char color = board[k];
    filled.data[k] = '#';
    IntVector positions;
    positions.push_back(k);
    IntStack bank;
    bank.push(k);

    bool hasLiberty = false;
    while (!bank.empty()) {
        int curr = bank.pop();
        int neighs[NUM] = { -1, -1, -1, -1 };
        neighbours(curr, N, neighs);
        for (int i = 0; i < NUM; i++) {
            if (neighs[i] == -1) { continue; }
            if (filled.data[neighs[i]] == color) {
                filled.data[neighs[i]] = '#';
                bank.push(neighs[i]);
                positions.push_back(neighs[i]);
            }
            if (filled.data[neighs[i]] == '.') {
                hasLiberty = true;
            }
        }
    }
    // if there is no liberty, clean the positions
    if (!hasLiberty) {
        for (int i = 0; i < positions.size(); i++) {
            board[positions.data[i]] = '.';
        }
    }
    return !hasLiberty;
}

__device__ thrust::pair<char, int> FloodFillForScore(const int& k, const int& N, char* board) {
    char color = board[k];
    board[k] = '#';
    int points = 1;
    IntStack bank;
    bank.push(k);
    bool dame = false;
    char colorTouched = 0;
    while (!bank.empty()) {
        int curr = bank.pop();
        int neighs[NUM] = { -1, -1, -1, -1 };
        neighbours(curr, N, neighs);
        for (int i = 0; i < NUM; i++) {
            if (neighs[i] == -1) { continue; }
            if (board[neighs[i]] == color) {
                board[neighs[i]] = '#';
                bank.push(neighs[i]);
                points++;
            }
            if (board[neighs[i]] == 'X' || board[neighs[i]] == 'O') {
                if (colorTouched == 0) {
                    colorTouched = board[neighs[i]];
                } else if (colorTouched != board[neighs[i]]) {
                    dame = true;
                }
            }
        }
    }
    if (dame) {
        return thrust::make_pair(0, 0);
    } else {
        return thrust::make_pair(colorTouched, points);
    }
}

__device__ void MakeMove(const int& k, const int& N, const char& color, char* board) {
    char other = color == 'X' ? 'O' : 'X';
    board[k] = color;
    for (int i = 0; i < N * N; i++) {
        if (board[i] == other) {
            FloodFillForElimination(i, N, board);
        }
    }
}

__device__ float CalculateScore(const int& N, char* board, const float& komi) {
    int black = 0, white = 0;
    for (int i = 0; i < N * N; i++) {
        if (board[i] == 'X') {
            black++;
        } else if (board[i] == 'O') {
            white++;
        } else if (board[i] == '.') {
            thrust::pair<char, int> pair = FloodFillForScore(i, N, board);
            if (pair.first == 'X') {
                black += pair.second;
            } else if (pair.first == 'O') {
                white += pair.second;
            }
        }
    }
    return black - (white + komi);
}