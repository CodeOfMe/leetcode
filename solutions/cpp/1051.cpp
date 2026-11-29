// 1051. Height Checker
#include "common.h"

class Solution {
public:
    // 比较原数组与排序后数组的不同位置数
    int heightChecker(vector<int>& heights) {
        vector<int> sorted = heights;
        sort(sorted.begin(), sorted.end());
        int res = 0;
        for (int i = 0; i < (int)heights.size(); i++)
            if (heights[i] != sorted[i]) res++;
        return res;
    }
};
