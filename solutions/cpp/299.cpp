// 299. Bulls and Cows
#include "common.h"
class Solution {
public:
    string getHint(string secret, string guess) {
        // 两个计数器分别记录 secret/guess 中未匹配的数字，一次遍历统计 A 和 B
        int s[10] = {0}, g[10] = {0}, a = 0, b = 0;
        for (int i = 0; i < (int)secret.size(); i++) {
            int ds = secret[i] - '0', dg = guess[i] - '0';
            if (ds == dg) { a++; continue; }
            if (s[dg] > 0) { b++; s[dg]--; g[dg]++; }
            if (g[ds] > 0) { b++; g[ds]--; s[ds]++; }
        }
        return to_string(a) + "A" + to_string(b) + "B";
    }
};
