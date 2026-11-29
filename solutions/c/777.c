// 777. Swap Adjacent in LR String
#include "common.h"

// 字典记录 L/R 在 start 与 end 中的位置，再比较字符序列与位置关系。
// L 只能左移，R 只能右移。
bool canTransform(char* start, char* end) {
    int ns = 0, ne = 0;
    // newS/newE：去掉 'X' 后的字符序列
    char newS[1001], newE[1001];
    for (int i = 0; start[i]; i++) if (start[i] != 'X') newS[ns++] = start[i];
    for (int i = 0; end[i]; i++) if (end[i] != 'X') newE[ne++] = end[i];
    newS[ns] = '\0'; newE[ne] = '\0';

    // 收集位置：sL,sR,eL,eR
    int sL[1001], sR[1001], eL[1001], eR[1001];
    int csL = 0, csR = 0, ceL = 0, ceR = 0;
    for (int i = 0; start[i]; i++) {
        if (start[i] == 'L') sL[csL++] = i;
        else if (start[i] == 'R') sR[csR++] = i;
    }
    for (int i = 0; end[i]; i++) {
        if (end[i] == 'L') eL[ceL++] = i;
        else if (end[i] == 'R') eR[ceR++] = i;
    }

    if (strcmp(newS, newE) == 0 && csL == ceL && csR == ceR) {
        // R 的起点必须 <= 终点，L 的起点必须 >= 终点
        int ok = 1;
        for (int i = 0; i < csR; i++) if (sR[i] > eR[i]) { ok = 0; break; }
        for (int i = 0; ok && i < csL; i++) if (sL[i] < eL[i]) { ok = 0; break; }
        if (ok) return true;
    }
    return false;
}
