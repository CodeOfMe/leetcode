// 514. Freedom Trail
#include "common.h"

class Solution {
    // 旋转环与键的最小步骤问题。
    // index_dict[c] 记录字符 c 在环中的所有位置；dp[i] 记录到达环上位置 i 的最小步骤数。
    // 环上两位置 i,j 的距离取顺时针/逆时针的较小者。
public:
    int findRotateSteps(string ring, string key) {
        int n = (int)ring.size();
        unordered_map<char, vector<int>> index_dict;
        for (int i = 0; i < n; i++) index_dict[ring[i]].push_back(i);

        vector<int> dp(n, 0);
        // 初始化：key 首字符在环中所有位置，初始步数为最小旋转 +1（按下按钮）
        for (int i : index_dict[key[0]])
            dp[i] = min(i, n - i) + 1;

        // 遍历 key 的其余字符，更新 dp
        for (int k = 1; k < (int)key.size(); k++) {
            char pre = key[k];   // 忠实还原 Python：pre = c，源位置集合与目标相同
            for (int i : index_dict[key[k]]) {
                int best = INT_MAX;
                for (int j : index_dict[pre]) {
                    int dist = (i >= j) ? min(i - j, n + j - i) : min(j - i, n + i - j);
                    best = min(best, dp[j] + dist);
                }
                dp[i] = best + 1;
            }
        }

        // 结果：key 末字符对应位置的最小 dp
        int res = INT_MAX;
        for (int i : index_dict[key.back()]) res = min(res, dp[i]);
        return res;
    }
};
