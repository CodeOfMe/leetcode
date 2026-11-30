// 810. Chalkboard Xor Game
#include "common.h"
class Solution {
public:
    // 偶数长度或异或和为 0 时先手必胜
    bool xorGame(vector<int>& nums) {
        int xr = 0;
        for (int x : nums) xr ^= x;
        return xr == 0 || (int)nums.size() % 2 == 0;
    }
};
