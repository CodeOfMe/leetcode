// 1138. Alphabet Board Path
#include "common.h"

// 字母 -> 坐标 (i/5, i%5)。移动顺序必须先左/上再下/右，
// 因为 'z' 在第 5 行只有 1 列，先下移会走到不存在的位置。
char* alphabetBoardPath(char* target) {
    int x = 0, y = 0; // 当前位置坐标
    int len = strlen(target);
    // 每个字符最多 5 步 + '!'，预留足够空间
    char* res = (char*)malloc(sizeof(char) * (len * 6 + 1));
    int p = 0;
    for (int idx = 0; idx < len; idx++) {
        int c = target[idx] - 'a';
        int xx = c / 5, yy = c % 5; // 目标坐标
        if (yy < y) for (int k = 0; k < y - yy; k++) res[p++] = 'L'; // 左移
        if (xx > x) for (int k = 0; k < xx - x; k++) res[p++] = 'D'; // 下移
        if (xx < x) for (int k = 0; k < x - xx; k++) res[p++] = 'U'; // 上移
        if (yy > y) for (int k = 0; k < yy - y; k++) res[p++] = 'R'; // 右移
        res[p++] = '!'; // 到达目标
        x = xx; y = yy;
    }
    res[p] = '\0';
    return res;
}
