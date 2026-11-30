// 771. Jewels and Stones
#include "common.h"

// 用布尔表标记宝石字符，再统计 stones 中属于宝石的字符数
int numJewelsInStones(char* jewels, char* stones) {
    bool isJewel[128] = {0};
    for (char* p = jewels; *p; p++) isJewel[(unsigned char)*p] = true;
    int cnt = 0;
    for (char* p = stones; *p; p++) {
        if (isJewel[(unsigned char)*p]) cnt++;
    }
    return cnt;
}
