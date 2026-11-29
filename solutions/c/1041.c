// 1041. Robot Bounded In Circle
#include "common.h"

// 模拟机器人：初始朝北 (dx,dy)=(0,1)。执行四遍指令集，若位置回到原点
// 说明有界（方向每 4 次一定复原，位置只需模拟 4 轮即可判定）。
bool isRobotBounded(char* instructions) {
    int x = 0, y = 0, dx = 0, dy = 1;
    for (int t = 0; t < 4; t++) {
        for (int p = 0; instructions[p]; p++) {
            char ins = instructions[p];
            if (ins == 'G') { x += dx; y += dy; }
            else if (ins == 'L') { int ndx = -dy; dy = dx; dx = ndx; }
            else { int ndx = dy; dy = -dx; dx = ndx; }
        }
    }
    return x == 0 && y == 0;
}
