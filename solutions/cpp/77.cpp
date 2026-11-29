// 77. Combinations
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 的 BFS 式逐数字扩展：维护当前组合集合，
    // 每加入一个数字 num，就把 num 追加到所有长度 < k 的已有组合后面。
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> bfs;
        bfs.emplace_back();   // 初始一个空组合 []
        for (int num = 1; num <= n; num++) {
            int base = (int)bfs.size();
            for (int i = 0; i < base; i++) {
                if ((int)bfs[i].size() < k) {
                    vector<int> arr = bfs[i];
                    arr.push_back(num);
                    bfs.push_back(std::move(arr));
                }
            }
        }
        vector<vector<int>> res;
        for (auto& arr : bfs)
            if ((int)arr.size() == k) res.push_back(std::move(arr));
        return res;
    }
};
