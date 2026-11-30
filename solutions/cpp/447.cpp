// 447. Number of Boomerangs
#include "common.h"

class Solution {
public:
    // 对每个点统计到其它点的距离频次，相同距离 c 个贡献 c*(c-1)
    int numberOfBoomerangs(vector<vector<int>>& points) {
        int res = 0;
        for (auto& p : points) {
            unordered_map<int, int> dic;
            for (auto& q : points) {
                int dx = p[0] - q[0], dy = p[1] - q[1];
                dic[dx * dx + dy * dy]++;
            }
            for (auto& kv : dic) res += kv.second * (kv.second - 1);
        }
        return res;
    }
};
