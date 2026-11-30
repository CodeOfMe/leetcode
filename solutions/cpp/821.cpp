// 821. Shortest Distance to a Character
#include "common.h"
class Solution {
public:
    // 两次扫描：正向记录到左侧最近 C 的距离，反向记录到右侧最近 C 的距离，取较小者。
    vector<int> shortestToChar(string S, char C) {
        int n = (int)S.size();
        vector<int> res(n);
        int prev = -n - 1;
        for (int i = 0; i < n; i++) {
            if (S[i] == C) prev = i;
            res[i] = i - prev;
        }
        prev = 2 * n + 1;
        for (int i = n - 1; i >= 0; i--) {
            if (S[i] == C) prev = i;
            res[i] = min(res[i], prev - i);
        }
        return res;
    }
};
