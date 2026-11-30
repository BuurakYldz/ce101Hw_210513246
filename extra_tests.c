#include <stdio.h>

/* Starter version for LeetCode 121. Compile with GCC in C99 mode. */
int maxProfit(int *prices, int pricesSize) {
    if (pricesSize < 2) {
        return 0;
    }

    int bestForBuy[pricesSize];   /* C99 variable-length array */

    for (int buy = 0; buy < pricesSize; buy++) {
        bestForBuy[buy] = 0;
        for (int sell = buy + 1; sell < pricesSize; sell++) {
            int profit = prices[sell] - prices[buy];
            if (profit > bestForBuy[buy]) {
                bestForBuy[buy] = profit;
            }
        }
    }

    int maxProfitFound = 0;
    for (int i = 0; i < pricesSize; i++) {
        if (bestForBuy[i] > maxProfitFound) {
            maxProfitFound = bestForBuy[i];
        }
    }
    return maxProfitFound;
}

/* Question 3e: the starter maxProfit() above is unchanged; only new inputs. */
int main(void) {
    int prices1[] = {7, 1, 5, 3, 6, 4};       /* handout test 1             */
    int prices2[] = {7, 6, 4, 3, 1};          /* handout test 2             */
    int prices3[] = {5};                      /* NEW, edge: one price       */
    int prices4[] = {9, 2};                   /* NEW, edge: two, falling    */
    int prices5[] = {3, 3, 5, 0, 0, 3, 1, 4}; /* NEW: minimum comes later   */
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
