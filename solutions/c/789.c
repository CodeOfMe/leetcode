// 789. Escape The Ghosts
#include "common.h"

// 你能比所有幽灵更快到达目标则成功逃脱
bool escapeGhosts(int** ghosts, int ghostsSize, int* ghostsColSize, int* target, int targetSize) {
    (void)ghostsColSize; (void)targetSize;
    int d = abs(target[0]) + abs(target[1]);   // 起点(原点)到目标的曼哈顿距离
    for (int i = 0; i < ghostsSize; i++) {
        // 任一幽灵能在你之前或同时到达目标，则失败
        if (abs(ghosts[i][0] - target[0]) + abs(ghosts[i][1] - target[1]) <= d)
            return false;
    }
    return true;
}
