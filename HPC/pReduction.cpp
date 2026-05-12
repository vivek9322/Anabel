#include <iostream>
#include <vector>
#include <omp.h>
#include <climits>

using namespace std;

// Minimum using a custom reduction pattern (Critical Section)
void min_reduction(vector<int> &arr) {
    int min_val = INT_MAX;
    #pragma omp parallel
    {
        int local_min = INT_MAX;
        #pragma omp for nowait
        for (int i = 0; i < arr.size(); i++) {
            if (arr[i] < local_min)
                local_min = arr[i];
        }
        #pragma omp critical
        {
            if (local_min < min_val)
                min_val = local_min;
        }
    }
    cout << "Minimum value: " << min_val << endl;
}

// Maximum using a custom reduction pattern (Critical Section)
void max_reduction(vector<int> &arr) {
    int max_val = INT_MIN;
    #pragma omp parallel
    {
        int local_max = INT_MIN;
        #pragma omp for nowait
        for (int i = 0; i < arr.size(); i++) {
            if (arr[i] > local_max)
                local_max = arr[i];
        }
        #pragma omp critical
        {
            if (local_max > max_val)
                max_val = local_max;
        }
    }
    cout << "Maximum value: " << max_val << endl;
}

// Sum using built-in OpenMP reduction clause
void sum_reduction(vector<int> &arr) {
    int sum = 0;
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
    }
    cout << "Sum: " << sum << endl;
}

// Average using built-in OpenMP reduction clause
void avg_reduction(vector<int> &arr) {
    int sum = 0;
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
    }
    double avg = (double)sum / arr.size();
    cout << "Average: " << avg << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n <= 0) return 0;

    vector<int> arr(n);
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    min_reduction(arr);
    max_reduction(arr);
    sum_reduction(arr);
    avg_reduction(arr);

    return 0;
}

/*
Sample Input:
5
10 20 5 40 30

Sample Output:
Enter number of elements: 5
Enter elements:
10 20 5 40 30
Minimum value: 5
Maximum value: 40
Sum: 105
Average: 21
*/