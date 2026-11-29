// 853. Car Fleet
#include "common.h"

class Solution {
public:
    // 按位置排序后从最靠近 target 的车开始统计车队数量
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = (int)position.size();
        if (n == 0) return 0;
        // pos -> vel，对应 Python 的字典 s
        unordered_map<int, int> s;
        for (int i = 0; i < n; i++) s[position[i]] = speed[i];
        sort(position.begin(), position.end());

        int res = 0;
        // 从最靠近 target 的车开始，若后车能追上前车则并入同一车队
        while (!position.empty()) {
            double cur = position.back();
            position.pop_back();
            res++;
            while (!position.empty() &&
                   (double)(s[position.back()] - s[(int)cur]) * (target - cur) / s[(int)cur]
                       >= cur - position.back()) {
                position.pop_back();
            }
        }
        return res;
    }
};
