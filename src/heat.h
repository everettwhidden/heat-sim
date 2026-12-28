#pragma once
#include <vector>

void step(const std::vector<std::vector<double>>& a, std::vector<std::vector<double>>& b, const double alpha) {
    int N = a.size();
    for (int i = 1; i < N-1; i++) {
        for (int j = 1; j < N-1; j++) {
            b[i][j] = a[i][j] + alpha * (a[i-1][j] + a[i+1][j] + a[i][j-1] + a[i][j+1] - 4*a[i][j]);
        }
    }
}