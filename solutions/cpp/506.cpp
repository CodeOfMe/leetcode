// 506. Relative Ranks
#include "common.h"
class Solution {
public:
    vector<string> findRelativeRanks(vector<int>& score) {
        // 按分数从大到小排序，前三名奖牌，其余为名次；再按原顺序输出。
        int n = (int)score.size();
        vector<int> order(n);
        for (int i = 0; i < n; i++) order[i] = i;
        sort(order.begin(), order.end(), [&](int a, int b) { return score[a] > score[b]; });

        vector<string> res(n);
        for (int i = 0; i < n; i++) {
            int idx = order[i];
            if (i == 0) res[idx] = "Gold Medal";
            else if (i == 1) res[idx] = "Silver Medal";
            else if (i == 2) res[idx] = "Bronze Medal";
            else res[idx] = to_string(i + 1);
        }
        return res;
    }
};
