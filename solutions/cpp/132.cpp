// 132. Palindrome Partitioning II
#include "common.h"
class Solution {
public:
    int minCut(string s) {
        int n = (int)s.size();
        if (n == 0) return 0;
        int base = n + 1;

        // pal[i] 记录从 i 出发所有回文子串的结束位置 j+1
        vector<vector<int>> pal(n);
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                bool ok = true;
                for (int a = i, b = j; a < b; a++, b--) {
                    if (s[a] != s[b]) { ok = false; break; }
                }
                if (ok) pal[i].push_back(j + 1);
            }
        }

        // 小根堆，状态打包为 cuts*base + (n - pos)，等价于按 (cuts, -pos) 升序
        priority_queue<int, vector<int>, greater<int>> q;
        unordered_set<int> used;
        int start = 0 * base + (n - 0);
        q.push(start);
        used.insert(start);

        while (!q.empty()) {
            int key = q.top(); q.pop();
            int cuts = key / base;
            int pos = n - (key % base);

            // 到达末尾：返回切割次数减一（最后一刀不需要）
            if (pos == n) return cuts - 1;

            for (int j : pal[pos]) {
                int nk = (cuts + 1) * base + (n - j);
                if (!used.count(nk)) {
                    used.insert(nk);
                    q.push(nk);
                }
            }
        }
        return 0;
    }
};
