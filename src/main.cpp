#include <iostream>
#include <vector>
#include <iomanip>
#include "heat.h"
#include <utility>

int main() {
    const int N = 5;
    const double alpha = 0.1;
    std::vector<std::vector<double>> a(N, std::vector<double>(N, 20.0));
    a[2][2] = 100;
    std::vector<std::vector<double>> b = a; 

    std::cout << std::fixed << std::setprecision(1);

    for (int s = 0; s < 10; s++) {
        step(a, b, alpha);
        std::swap(a, b);

        for (int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                std::cout << a[i][j] << " ";
            }
            std::cout << "\n";
        }

        std::cout << "\n";
    }

    return 0;
}
