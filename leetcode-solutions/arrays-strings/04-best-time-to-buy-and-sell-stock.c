#include <stdio.h>

int maxProfit(int* prices, int pricesSize) {
    if (pricesSize <= 1) {
        return 0;
    }

    int minPrice = prices[0];
    int bestProfit = 0;

    for (int i = 1; i < pricesSize; i++) {
        if (prices[i] < minPrice) {
            minPrice = prices[i];
        } else if (prices[i] - minPrice > bestProfit) {
            bestProfit = prices[i] - minPrice;
        }
    }

    return bestProfit;
}

int main(void) {
    int p1[] = {7, 1, 5, 3, 6, 4};
    printf("Test 1: %d\n", maxProfit(p1, 6));

    int p2[] = {7, 6, 4, 3, 1};
    printf("Test 2: %d\n", maxProfit(p2, 5));

    int p3[] = {5};
    printf("Test 3: %d\n", maxProfit(p3, 1));

    return 0;
}
