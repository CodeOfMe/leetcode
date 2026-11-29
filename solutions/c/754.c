// 754. Reach a Number
#include "common.h"

// 贪心：每次多走一步 step，pos 累加 step。当 pos >= target 且 (pos-target) 为偶数时，
// 可以把某一步反向来抵消差值。返回所需最小步数。
int reachNumber(int target) {
    if (target < 0) target = -target; // 取绝对值
    int pos = 0, step = 0;
    while (pos < target || (pos - target) % 2 != 0) {
        step++;
        pos += step;
    }
    return step;
}
