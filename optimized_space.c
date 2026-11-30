#include <stdio.h>

/*
 * LeetCode 121 - Best Time to Buy and Sell Stock
 * Time- AND space-optimized version: O(n) time, O(1) auxiliary space.
 *
 * Observation: when we process day i we only ever need the minimum of the
 * days before it, never an older entry of the minSoFar[] array. So one
 * integer variable (minPrice) is enough. Single pass over the prices.
 *
 * Compile: gcc -std=c99 -Wall -Wextra optimized_space.c -o optimized_space
 */
int maxProfit(int *prices, int pricesSize) {
    if (pricesSize < 2) {
        return 0;
    }

    int minPrice = prices[0];      /* cheapest price seen so far        */
    int maxProfitFound = 0;        /* best profit found so far (>= 0)   */

    for (int day = 1; day < pricesSize; day++) {
        /* 1) Try selling today, buying at the cheapest EARLIER day. */
        int profit = prices[day] - minPrice;
        if (profit > maxProfitFound) {
            maxProfitFound = profit;
        }
        /* 2) Only afterwards may today become the new cheapest buy day,
              so we can never sell before (or on the same day as) buying. */
        if (prices[day] < minPrice) {
            minPrice = prices[day];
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
