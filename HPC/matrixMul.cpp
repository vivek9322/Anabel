#include <iostream>
#include <vector>

using namespace std;

// Normal Sequential Matrix Multiplication
void matrixMul(int *A, int *B, int *C, int N) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                // Formula for 1D array representing 2D matrix: [row * N + col]
                sum += A[row * N + k] * B[k * N + col];
            }
            C[row * N + col] = sum;
        }
    }
}

int main() {
    int N;
    cout << "Enter size of matrix (NxN): ";
    if (!(cin >> N) || N <= 0) return 0;

    // Allocate memory on host
    int *h_A = new int[N * N];
    int *h_B = new int[N * N];
    int *h_C = new int[N * N];

    cout << "Enter elements of matrix A (" << N << "x" << N << "):\n";
    for (int i = 0; i < N * N; i++) {
        cin >> h_A[i];
    }

    cout << "Enter elements of matrix B (" << N << "x" << N << "):\n";
    for (int i = 0; i < N * N; i++) {
        cin >> h_B[i];
    }

    // Perform Multiplication
    matrixMul(h_A, h_B, h_C, N);

    // Output result
    cout << "\nResult Matrix:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << h_C[i * N + j] << " ";
        }
        cout << endl;
    }

    // Free memory
    delete[] h_A;
    delete[] h_B;
    delete[] h_C;

    return 0;
}

/*
Sample Input:
2
1 2
3 4
5 6
7 8

Sample Output:
Enter size of matrix (NxN): 2
Enter elements of matrix A:
1 2 3 4
Enter elements of matrix B:
5 6 7 8

Result Matrix:
19 22 
43 50 
*/