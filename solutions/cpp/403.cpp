// 403. Frog Jump
#include "common.h"
class Solution {
public:
    bool canCross(vector<int>& stones) {
        // 记忆化搜索：dfs(unit,last) 表示当前在 unit、上次跳 last 步，能否跳到终点
        unordered_set<int> stoneSet(stones.begin(), stones.end());
        if (!stoneSet.count(1)) return false;
        int target = stones.back();
        unordered_map<long long, bool> memo;
        function<bool(int,int)> dfs = [&](int unit, int last) -> bool {
            if (unit == target) return true;
            long long key = ((long long)unit << 20) | last;
            auto it = memo.find(key);
            if (it != memo.end()) return it->second;
            bool res = false;
            for (int d = -1; d <= 1 && !res; d++) {
                int move = last + d;
                if (move > 0 && stoneSet.count(unit + move))
                    res = dfs(unit + move, move);
            }
            memo[key] = res;
            return res;
        };
        return dfs(1, 1);
    }
};
