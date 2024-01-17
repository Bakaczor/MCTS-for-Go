#include <device_launch_parameters.h>

#include "device.cuh"

size_t jenkins_hash(const char* key) {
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

thrust::device_vector<int> neighbours(const int& k, const int& N) {
    thrust::device_vector<int> neighbours;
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

thrust::device_vector<int> diagonal_neighbours(const int& k, const int& N) {
    thrust::device_vector<int> neighbours;
    const int N2 = N * N;
    const int nw = k - N - 1;
    const int ne = k - N + 1;
    const int sw = k + N - 1;
    const int se = k + N + 1;
    if (nw > 0) {
        neighbours.push_back(nw);
    }
    if (sw < N2) {
        neighbours.push_back(sw);
    }
    if (ne > 0) {
        neighbours.push_back(ne);
    }
    if (se < N2) {
        neighbours.push_back(se);
    }
    return neighbours;
}

bool IsEyeish(const int& k, const char& color, const thrust::device_vector<char>& board) {
    bool flag = true;
    for (const int& i : neighbours(k, board.size())) {
        if (!(board[i] == color || board[i] == ' ')) {
            flag = false;
            break;
        }
    }
    return flag;
}

bool IsEye(const int& k, const char& color, const thrust::device_vector<char>& board) {
    if (!IsEyeish(k, color, board)) { return false; }
    bool flag = true;
    int notColor = 0;
    for (const int& i : diagonal_neighbours(k, board.size())) {
        if (!(board[i] == color || board[i] == ' ')) {
            notColor++;
        }
        if (notColor > 1) {
            flag = false;
            break;
        }
    }
    return flag;
}

bool ValidateMove(const char& color, const int& k, const thrust::device_vector<char>& board, size_t previousHash) {
    // check if occupied
    if (board[k] != '.') {
        return false;
    }

    // check if eye
    if (IsEye(k, color, board)) {
        return false;
    }

    // check Ko rule
    thrust::device_vector<char> copy(board);
    MakeMove(color, k, copy);
    size_t hash = jenkins_hash(copy.data().get());
    if (hash == previousHash) {
        return false;
    }

    // check suicides
    for (int i = 0; i < copy.size(); i++) {
        if (copy[i] == color) {
            bool suicide = FloodFillForElimination(i, copy);
            if (suicide) {
                return false;
            }
        }
    }

    return true;
}

bool FloodFillForElimination(const int& k, thrust::device_vector<char>& board) {
    thrust::device_vector<char> filled(board);
    char color = board[k];
    filled[k] = '#';
    thrust::device_vector<int> positions{ k };
    thrust::device_vector<int> bank;
    bank.push_back(k);
    bool hasLiberty = false;
    while (!bank.empty()) {
        int curr = bank.back();
        bank.pop_back();
        for (const int& pos : neighbours(curr, filled.size())) {
            if (filled[pos] == color) {
                filled[pos] = '#';
                bank.push_back(pos);
                positions.push_back(pos);
            }
            if (filled[pos] == '.') {
                hasLiberty = true;
            }
        }
    }
    // if there is no liberty, clean the positions
    if (!hasLiberty) {
        for (const int& pos : positions) {
            board[pos] = '.';
        }
    }
    return !hasLiberty;
}

thrust::pair<char, int> FloodFillForScore(const int& k, thrust::device_vector<char>& board) {
    char color = board[k];
    board[k] = '#';
    int points = 1;
    thrust::device_vector<int> bank;
    bank.push_back(k);
    bool dame = false;
    char colorTouched = 0;
    while (!bank.empty()) {
        int curr = bank.back();
        bank.pop_back();
        for (const int& pos : neighbours(curr, board.size())) {
            if (board[pos] == color) {
                board[pos] = '#';
                bank.push_back(pos);
                points++;
            }
            if (board[pos] == 'X' || board[pos] == 'O') {
                if (colorTouched == 0) {
                    colorTouched = board[pos];
                } else if (colorTouched != board[pos]) {
                    dame = true;
                }
            }
        }
    }
    if (dame) {
        return std::make_pair(0, 0);
    } else {
        return std::make_pair(colorTouched, points);
    }
}

void MakeMove(const char& color, const int& k, thrust::device_vector<char>& board) {
    board[k] = color;
    char other = color == 'X' ? 'O' : 'X';
    for (int i = 0; i < board.size(); i++) {
        if (board[i] == other) {
            FloodFillForElimination(i, board);
        }
    }
}

float CalculateScore(thrust::device_vector<char>& board, float komi) {
    int black = 0, white = 0;
    for (int i = 0; i < board.size(); i++) {
        if (board[i] == 'X') {
            black++;
        } else if (board[i] == 'O') {
            white++;
        } else if (board[i] == '.') {
            thrust::pair<char, int> pair = FloodFillForScore(i, board);
            if (pair.first == 'X') {
                black += pair.second;
            } else if (pair.first == 'O') {
                white += pair.second;
            }
        }
    }
    return black - (white + komi);
}