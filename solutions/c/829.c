// 829. Consecutive Numbers Sum
#include "common.h"

int consecutiveNumbersSum(int n) {
    int cnt = 0;
    for (int d = 1; ; d++) {
        long long diff = (long long)d * (d - 1) / 2;  // 前 d 项增量之和
        long long nd = (long long)n - diff;           // 剩余需要均分给 d 项的部分
        if (nd <= 0) break;
        if (nd % d == 0) cnt++;
    }
    return cnt;
}
