// 1247. Minimum Swaps to Make Strings Equal
#include "common.h"

// 统计错位对 xy(a=x,b=y) 与 yx(a=y,b=x) 的个数。
// 同向错位两两配对各需 1 次交换；剩余一对异向错位需 2 次交换。
int minimumSwap(char* s1, char* s2) {
    int xy = 0, yx = 0;
    for (int i = 0; s1[i]; i++) {
        if (s1[i] == 'x' && s2[i] == 'y') xy++;
        else if (s1[i] == 'y' && s2[i] == 'x') yx++;
    }
    if (xy % 2 != yx % 2) return -1;
    return (xy + yx) / 2 + (xy % 2) * 2;
}
