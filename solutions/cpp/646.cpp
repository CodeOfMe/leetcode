// 646. Maximum Length of Pair Chain
#include "common.h"

class Solution {
public:
    // 按每对第二个值排序后贪心：前驱的右值 < 当前左值即可延长链路
    int findLongestChain(vector<vector<int>>& pairs) {
        sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        int res = 1, pre = pairs[0][1];
        for (int i = 1; i < (int)pairs.size(); i++) {
            if (pre < pairs[i][0]) {
                pre = pairs[i][1];
                res++;
            }
        }
        return res;
    }
};
