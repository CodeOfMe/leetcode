// 769. Max Chunks To Make Sorted
#include "common.h"

class Solution {
public:
    // 遍历维护已遍历最大值 max_seen 与计数 total_seen，
    // 当 max_seen == total_seen - 1 说明左侧正好是 0..max_seen，可切一块。
    int maxChunksToSorted(vector<int>& arr) {
        int max_seen = 0, total_seen = 0, res_count = 0;
        for (int num : arr) {
            max_seen = std::max(max_seen, num);   // 更新已遍历中的最大值
            total_seen += 1;                       // 已遍历元素计数
            if (max_seen == total_seen - 1)        // 可以分割一个有序块
                res_count += 1;
        }
        return res_count;                          // 可分块的数量
    }
};
