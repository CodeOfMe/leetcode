// 42. Trapping Rain Water
#include "common.h"
class Solution {
public:
    int trap(vector<int>& height) {
        // 先用 left 记录每个位置左侧最高墙的高度，再反向遍历统计储水量
        int n = (int)height.size();
        vector<int> left(n);
        int res = 0, l = 0;
        for (int i = 0; i < n; i++) { left[i] = l; if (height[i] > l) l = height[i]; }
        int r = 0;
        for (int i = n - 1; i >= 0; i--) {
            int roof = min(left[i], r);
            if (roof > height[i]) res += roof - height[i];
            if (height[i] > r) r = height[i];
        }
        return res;
    }
};
