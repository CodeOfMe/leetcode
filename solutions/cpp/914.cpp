// 914. X of a Kind in a Deck of Cards
#include "common.h"

class Solution {
public:
    bool hasGroupsSizeX(vector<int>& deck) {
        // 统计每张牌的数量，再对所有数量求最大公约数，只要 GCD >= 2 就能分组
        map<int, int> cnt;
        for (int v : deck) cnt[v]++;
        int g = 0;
        for (auto& kv : cnt) g = std::gcd(g, kv.second);
        return g != 1;
    }
};
