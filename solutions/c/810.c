// 810. Chalkboard Xor Game
#include "common.h"

// 偶数长度或异或和为 0 时先手必胜。
bool xorGame(int* nums, int numsSize) {
    int xr = 0;
    for (int i = 0; i < numsSize; i++) xr ^= nums[i];
    return xr == 0 || (numsSize % 2 == 0);
}
