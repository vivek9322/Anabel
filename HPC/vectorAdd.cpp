#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

// Parallel Vector Addition using OpenMP
void vectorAdd(int *A, int *B, int *C, int n) {
    // This pragma tells the compiler to split the loop across multiple CPU cores
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        C[i] = A[i] + B[i];
    }
}

int main() {
    int n;
    cout << "Enter size of vectors: ";
    if (!(cin >> n) || n <= 0) return 0;

    // Allocate memory on host (CPU)
    int *h_A = new int[n];
    int *h_B = new int[n];
    int *h_C = new int[n];

    cout << "Enter elements of vector A:\n";
    for (int i = 0; i < n; i++) cin >> h_A[i];

    cout << "Enter elements of vector B:\n";
    for (int i = 0; i < n; i++) cin >> h_B[i];

    // Record start time
    double start = omp_get_wtime();

    // Perform addition
    vectorAdd(h_A, h_B, h_C, n);

    // Record end time
    double end = omp_get_wtime();

    cout << "\nResult (A + B):\n";
    for (int i = 0; i < n; i++) {
        cout << h_C[i] << " ";
    }
    
    cout << "\n\nTime taken: " << end - start << " seconds" << endl;

    // Free CPU memory
    delete[] h_A;
    delete[] h_B;
    delete[] h_C;

    return 0;
}

/*
Sample Input:
5
1 2 3 4 5
5 4 3 2 1

Sample Output:
Result (A + B):
6 6 6 6 6
*/