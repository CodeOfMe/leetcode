// 996. Number of Squareful Arrays
#include "common.h"
class Solution {
public:
    unordered_map<int, int> cnt;
    unordered_map<int, vector<int>> nex;
    long long res = 0;

    static bool is_square(int s) {
        int r = (int)(sqrt((double)s) + 0.5);
        return r * r == s;
    }

    void dfs(int num) {
        if (cnt.empty()) { res += 1; }
        for (int nw : nex[num]) {
            if (cnt.count(nw)) {
                if (--cnt[nw] == 0) cnt.erase(nw);
                dfs(nw);
                ++cnt[nw];
            }
        }
    }

    int numSquarefulPerms(vector<int>& A) {
        res = 0;
        nex.clear();
        cnt.clear();
        for (int a : A) cnt[a] += 1;
        set<int> uniq(A.begin(), A.end());
        // 构建邻接关系：a+b 为完全平方（不同值去重）
        for (int a : uniq)
            for (int b : uniq)
                if (is_square(a + b)) nex[a].push_back(b);
        for (int a : uniq) {
            if (--cnt[a] == 0) cnt.erase(a);
            dfs(a);
            ++cnt[a];
        }
        return (int)res;
    }
};
