#include <stdio.h>
#include <time.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>

// Recursive Function
// This function calculates the binomial coefficient using a recursive approach.
unsigned long long binomialCoeff1(int n, int k) {
    if (k == 0 || k == n) {
        return 1;
    }
    return binomialCoeff1(n - 1, k - 1) + binomialCoeff1(n - 1, k);
}

// Bottom-up Dynamic Programming
// This function calculates the binomial coefficient using a bottom-up dynamic programming approach.
unsigned long long binomialCoeff2(int n, int k) {
    unsigned long long C[n + 1][k + 1];

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= (i < k ? i : k); j++) {
            if (j == 0 || j == i) {
                C[i][j] = 1;
            }
            else {
                C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
            }
        }
    }
    return C[n][k];
}

// Top-down Dynamic Programming
// This function calculates the binomial coefficient using a top-down dynamic programming approach.
unsigned long long binomialCoeff3(int n, int k, unsigned long long arr[100][100]) {
    if (k == 0 || k == n) {
        return 1;
    }
    if (arr[n][k] != -1) {
        return arr[n][k];
    }
    arr[n][k] = binomialCoeff3(n - 1, k - 1, arr) + binomialCoeff3(n - 1, k, arr);
    return arr[n][k];
}

// Main function
// This is where the program starts execution.
int main() {
    unsigned long long arr[100][100];
    
    struct timespec start, end;
    double cpu_time_used;
	for(int i = 0; i < 10; i++){
		int n = rand() % 49 + 1;  // 1-50
		int k = rand() % n + 1;  // 1-n

		memset(arr, -1, 100 * 100 * sizeof(unsigned long long));
		printf("Loop %d with n=%d and k=%d\n", i + 1, n, k);
		printf("========================================\n");
		clock_gettime(CLOCK_MONOTONIC, &start);
		printf("[Recursive] Value of C(%d, %d) is %llu\n", n, k, binomialCoeff1(n, k));
		clock_gettime(CLOCK_MONOTONIC, &end);
		cpu_time_used = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
		printf("Time taken by recursive method: %.6f ms\n", cpu_time_used);

		clock_gettime(CLOCK_MONOTONIC, &start);
		printf("[BottomUp] Value of C(%d, %d) is %llu\n", n, k, binomialCoeff2(n, k));
		clock_gettime(CLOCK_MONOTONIC, &end);
		cpu_time_used = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
		printf("Time taken by bottom-up method: %.6f ms\n", cpu_time_used);

		clock_gettime(CLOCK_MONOTONIC, &start);
		printf("[TopDown] Value of C(%d, %d) is %llu\n", n, k, binomialCoeff3(n, k, arr));
		clock_gettime(CLOCK_MONOTONIC, &end);
		cpu_time_used = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
		printf("Time taken by top-down method: %.6f ms\n", cpu_time_used);
		printf("========================================\n");
	}
	
    return 0;
}
