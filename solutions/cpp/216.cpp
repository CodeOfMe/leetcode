// 216. Combination Sum III
#include "common.h"
class Solution {
public:
    // Python 用队列 pop(0)（FIFO 广度优先）：状态 (sm, path, index, k)
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> res;
        struct St { int sm, k, index; vector<int> path; };
        deque<St> q;
        q.push_back({0, k, 0, {}});
        while (!q.empty()) {
            St cur = q.front(); q.pop_front();
            for (int i = cur.index; i < 9; i++) {
                int v = i + 1; // nums[i]
                if (cur.sm + v < n && cur.k > 0) {
                    vector<int> np = cur.path; np.push_back(v);
                    q.push_back({cur.sm + v, cur.k - 1, i + 1, np});
                } else if (cur.sm + v == n && cur.k == 1) {
                    vector<int> cp = cur.path; cp.push_back(v);
                    res.push_back(cp);
                }
            }
        }
        return res;
    }
};
