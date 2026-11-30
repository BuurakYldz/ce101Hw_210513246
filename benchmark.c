#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Cross-check and rough timing of the three versions (Question 4e).
 * The three functions are copies of maxProfit() from original.c,
 * optimized_time.c and optimized_space.c, renamed so they fit in one file.
 * Arrays are allocated with malloc() here so very large n does not overflow
 * the stack. Timings depend on compiler, flags and machine.
 *
 * Compile: gcc -std=c99 -Wall -Wextra -O2 tests/benchmark.c -o benchmark
 */
static int maxProfitOriginal(int *prices, int pricesSize) {
    if (pricesSize < 2) return 0;
    int *bestForBuy = malloc((size_t)pricesSize * sizeof(int));
    for (int buy = 0; buy < pricesSize; buy++) {
        bestForBuy[buy] = 0;
        for (int sell = buy + 1; sell < pricesSize; sell++) {
            int profit = prices[sell] - prices[buy];
            if (profit > bestForBuy[buy]) bestForBuy[buy] = profit;
        }
    }
    int maxProfitFound = 0;
    for (int i = 0; i < pricesSize; i++)
        if (bestForBuy[i] > maxProfitFound) maxProfitFound = bestForBuy[i];
    free(bestForBuy);
    return maxProfitFound;
}

static int maxProfitTime(int *prices, int pricesSize) {
    if (pricesSize < 2) return 0;
    int *minSoFar = malloc((size_t)pricesSize * sizeof(int));
    minSoFar[0] = prices[0];
    for (int i = 1; i < pricesSize; i++)
        minSoFar[i] = (prices[i] < minSoFar[i - 1]) ? prices[i] : minSoFar[i - 1];
    int maxProfitFound = 0;
    for (int sell = 1; sell < pricesSize; sell++) {
        int profit = prices[sell] - minSoFar[sell - 1];
        if (profit > maxProfitFound) maxProfitFound = profit;
    }
    free(minSoFar);
    return maxProfitFound;
}

static int maxProfitSpace(int *prices, int pricesSize) {
    if (pricesSize < 2) return 0;
    int minPrice = prices[0], maxProfitFound = 0;
    for (int day = 1; day < pricesSize; day++) {
        int profit = prices[day] - minPrice;
        if (profit > maxProfitFound) maxProfitFound = profit;
        if (prices[day] < minPrice) minPrice = prices[day];
    }
    return maxProfitFound;
}

static double seconds(int (*f)(int *, int), int *a, int n, int *result) {
    clock_t start = clock();
    *result = f(a, n);
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main(void) {
    srand(121);

    /* 1) Correctness: 2000 random arrays of length 0..30, values 0..20. */
    int mismatches = 0;
    for (int t = 0; t < 2000; t++) {
        int a[30], n = rand() % 31;
        for (int i = 0; i < n; i++) a[i] = rand() % 21;
        int r1 = maxProfitOriginal(a, n), r2 = maxProfitTime(a, n), r3 = maxProfitSpace(a, n);
        if (r1 != r2 || r1 != r3) mismatches++;
    }
    printf("Random cross-check: 2000 arrays, %d mismatches\n\n", mismatches);

    /* 2) Rough timing. */
    int sizes[] = {1000, 10000, 50000, 100000};
    printf("%8s | %14s | %14s | %14s\n", "n", "original (s)", "opt_time (s)", "opt_space (s)");
    printf("---------+----------------+----------------+---------------\n");
    for (int k = 0; k < 4; k++) {
        int n = sizes[k];
        int *a = malloc((size_t)n * sizeof(int));
        for (int i = 0; i < n; i++) a[i] = rand() % 10000;
        int r1, r2, r3;
        double t1 = seconds(maxProfitOriginal, a, n, &r1);
        double t2 = seconds(maxProfitTime, a, n, &r2);
        double t3 = seconds(maxProfitSpace, a, n, &r3);
        printf("%8d | %14.6f | %14.6f | %14.6f   (results %d/%d/%d)\n", n, t1, t2, t3, r1, r2, r3);
        free(a);
    }
    return 0;
}
