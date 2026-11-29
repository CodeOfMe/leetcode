// 914. X of a Kind in a Deck of Cards
#include "common.h"

static int gcd_(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

bool hasGroupsSizeX(int* deck, int deckSize) {
    // 统计每张牌的数量，再对所有数量求最大公约数，只要 GCD >= 2 就能分组
    int* cnt = (int*)calloc(1001, sizeof(int));
    for (int i = 0; i < deckSize; i++) cnt[deck[i]]++;
    int g = 0;
    for (int i = 0; i <= 1000; i++) {
        if (cnt[i]) g = gcd_(g, cnt[i]);
    }
    free(cnt);
    return g != 1;
}
