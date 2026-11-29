// 565. Array Nesting
#include "common.h"
class Solution {
public:
    // 沿 nums[i] 跳转构成若干环，返回最长环的长度
    int arrayNesting(vector<int>& nums) {
        int n = nums.size();
        vector<char> visited(n, 0);
        int best = 0;
        for (int i = 0; i < n; i++) {
            if (visited[i]) continue;  // 该下标已属于某个处理过的环
            int start = i, j = i, len = 1;  // 环的第一个节点计数为 1
            visited[j] = 1;
            while (nums[i] != start) {      // 未回到起点就继续
                len++;                      // 增加当前环长度
                i = nums[i];                // 跳到下一个位置
                visited[i] = 1;             // 标记新节点已访问
            }
            best = max(best, len);
        }
        return best;  // 所有环的最大长度
    }
};
