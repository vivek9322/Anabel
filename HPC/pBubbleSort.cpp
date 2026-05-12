#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

// Sequential Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Parallel Bubble Sort (Odd-Even Sort)
void parallelBubbleSort(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        // Odd phase
        #pragma omp parallel for
        for (int j = 1; j < n; j += 2) {
            if (arr[j] < arr[j - 1]) {
                swap(arr[j], arr[j - 1]);
            }
        }
        
        // Even phase
        #pragma omp parallel for
        for (int j = 2; j < n; j += 2) {
            if (arr[j] < arr[j - 1]) {
                swap(arr[j], arr[j - 1]);
            }
        }
    }
}

// Print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int* arr = new int[n];
    int* arr2 = new int[n];

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        arr2[i] = arr[i];
    }

    double start, end;

    // Sequential
    start = omp_get_wtime();
    bubbleSort(arr, n);
    end = omp_get_wtime();
    cout << "\nSequential Sorted Array: ";
    printArray(arr, n);
    cout << "Time (Sequential): " << end - start << " seconds\n";

    // Parallel
    start = omp_get_wtime();
    parallelBubbleSort(arr2, n);
    end = omp_get_wtime();
    cout << "\nParallel Sorted Array: ";
    printArray(arr2, n);
    cout << "Time (Parallel): " << end - start << " seconds\n";

    // free memory
    delete[] arr;
    delete[] arr2;

    return 0;
}

/*
Sample Input:
10
10 9 8 7 6 5 4 3 2 1

Sample Output:
Enter number of elements: 10
Enter elements:
10 9 8 7 6 5 4 3 2 1

Sequential Sorted Array: 1 2 3 4 5 6 7 8 9 10 
Time (Sequential): 0.000002 seconds

Parallel Sorted Array: 1 2 3 4 5 6 7 8 9 10 
Time (Parallel): 0.000450 seconds
*/