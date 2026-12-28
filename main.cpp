#include <iostream>
#include <vector>
#include <iomanip>

int main() {
    const int N = 5;
    const double alpha = 0.1;
    std::vector<std::vector<double>> a(N, std::vector<double>(N, 20.0));
    a[2][2] = 100;
    std::vector<std::vector<double>> b = a; 

    std::cout << std::fixed << std::setprecision(1);

    for (int s = 0; s < 10; s++) {
        for (int i = 1; i < N-1; i++) {
            for (int j = 1; j < N-1; j++) {
                b[i][j] = a[i][j] + alpha * (a[i-1][j] + a[i+1][j] + a[i][j-1] + a[i][j+1] - 4*a[i][j]);
            }
        }
        a = b;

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
