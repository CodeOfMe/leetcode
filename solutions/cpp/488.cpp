// 488. Zuma Game
#include "common.h"
class Solution {
    unordered_map<char, int> c; // Counter(hand)

    // DFS：s 当前字符串状态。返回最少步数，无法完成返回 -1
    int dfs(string s) {
        if (s.empty()) return 0;
        int res = INT_MAX;
        int i = 0;
        while (i < (int)s.size()) {
            int j = i + 1;
            while (j < (int)s.size() && s[i] == s[j]) j += 1;
            int incr = 3 - (j - i);
            if (c[s[i]] >= incr) {
                if (incr < 0) incr = 0;
                c[s[i]] -= incr;
                int tep = dfs(s.substr(0, i) + s.substr(j));
                if (tep >= 0) res = min(res, tep + incr);
                c[s[i]] += incr;
            }
            i = j;
        }
        return (res != INT_MAX) ? res : -1;
    }

public:
    int findMinStep(string board, string hand) {
        for (char ch : hand) c[ch] += 1;
        return dfs(board);
    }
};
