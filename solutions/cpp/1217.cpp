// 1217. Minimum Cost to Move Chips
#include "common.h"
class Solution {
public:
    // 移动到同奇偶位置成本 0，跨奇偶成本 1；统计奇偶个数取较小者
    int minCostToMoveChips(vector<int>& position) {
        int odd = 0;
        for (int p : position) if (p % 2) odd++;
        int even = (int)position.size() - odd;
        return min(odd, even);
    }
};
