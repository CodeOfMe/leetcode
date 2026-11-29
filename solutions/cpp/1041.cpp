// 1041. Robot Bounded In Circle
#include "common.h"

class Solution {
public:
    // 模拟四遍指令集，初始朝北，若回到原点则有界
    bool isRobotBounded(string instructions) {
        int x = 0, y = 0, dx = 0, dy = 1;
        for (int t = 0; t < 4; t++) {
            for (char ins : instructions) {
                if (ins == 'G') { x += dx; y += dy; }
                else if (ins == 'L') { int ndx = -dy; dy = dx; dx = ndx; }
                else { int ndx = dy; dy = -dx; dx = ndx; }
            }
        }
        return x == 0 && y == 0;
    }
};
