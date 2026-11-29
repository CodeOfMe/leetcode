// 657. Robot Return to Origin
#include "common.h"

// 统计四个方向的位移，最终回到原点 (0,0) 即返回 true
bool judgeCircle(char* moves) {
    int x = 0, y = 0;
    for (char* p = moves; *p; p++) {
        if (*p == 'R') x++;
        else if (*p == 'L') x--;
        else if (*p == 'U') y++;
        else if (*p == 'D') y--;
    }
    return x == 0 && y == 0;
}
