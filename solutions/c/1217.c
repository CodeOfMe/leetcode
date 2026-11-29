// 1217. Minimum Cost to Move Chips
#include "common.h"

// 移动到同奇偶位置成本 0，跨奇偶成本 1；统计奇偶个数取较小者
int minCostToMoveChips(int* position, int positionSize) {
    int odd = 0;
    for (int i = 0; i < positionSize; i++)
        if (position[i] % 2) odd++;
    int even = positionSize - odd;
    return odd < even ? odd : even;
}
