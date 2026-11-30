#include <stdio.h>

/*
 * LeetCode 121 - Best Time to Buy and Sell Stock
 * Time-optimized version: O(n) time, O(n) auxiliary space.
 *
 * Idea: the best day to buy before day i is simply the cheapest price seen
 * on days 0..i-1. Instead of re-scanning all earlier days for every sell day
 * (what the starter code effectively does), we compute this "minimum so far"
 * once and reuse it. Here it is stored in an array minSoFar[] so that the
 * reuse of earlier information is easy to see; optimized_space.c removes it.
 *
 * Compile: gcc -std=c99 -Wall -Wextra optimized_time.c -o optimized_time
 */
int maxProfit(int *prices, int pricesSize) {
    if (pricesSize < 2) {
        return 0;
    }

    int minSoFar[pricesSize];          /* minSoFar[i] = min(prices[0..i]) */
    minSoFar[0] = prices[0];
    for (int i = 1; i < pricesSize; i++) {
        minSoFar[i] = (prices[i] < minSoFar[i - 1]) ? prices[i] : minSoFar[i - 1];
    }

    int maxProfitFound = 0;
    for (int sell = 1; sell < pricesSize; sell++) {
        /* Best purchase for this sell day is the cheapest EARLIER day. */
        int profit = prices[sell] - minSoFar[sell - 1];
        if (profit > maxProfitFound) {
            maxProfitFound = profit;
        }
    }
    return maxProfitFound;
}

int main(void) {
    int prices1[] = {7, 1, 5, 3, 6, 4};
    int prices2[] = {7, 6, 4, 3, 1};
    int prices3[] = {5};                       /* edge case: one price      */
    int prices4[] = {9, 2};                    /* edge case: two, falling   */
    int prices5[] = {3, 3, 5, 0, 0, 3, 1, 4};  /* minimum appears later     */
    int n1 = (int)(sizeof(prices1) / sizeof(prices1[0]));
    int n2 = (int)(sizeof(prices2) / sizeof(prices2[0]));
    int n3 = (int)(sizeof(prices3) / sizeof(prices3[0]));
    int n4 = (int)(sizeof(prices4) / sizeof(prices4[0]));
    int n5 = (int)(sizeof(prices5) / sizeof(prices5[0]));

    printf("Test 1: %d (expected 5)\n", maxProfit(prices1, n1));
    printf("Test 2: %d (expected 0)\n", maxProfit(prices2, n2));
    printf("Test 3: %d (expected 0)\n", maxProfit(prices3, n3));
    printf("Test 4: %d (expected 0)\n", maxProfit(prices4, n4));
    printf("Test 5: %d (expected 4)\n", maxProfit(prices5, n5));
    return 0;
}
