// 672. Bulb Switcher II
#include "common.h"

// 灯的翻转只有 4 种独立操作（按键 1/2/3/4），周期与灯位以 2/3 为模循环，
// 所以只需考虑前 3 盏灯的所有状态；再结合按键次数 m 的上界取 min。
int flipLights(int n, int m) {
    n = n < 3 ? n : 3;                    // 只有前 3 盏灯的状态有意义
    int limit = 1 << n;                   // 前 n 盏灯的全部组合数 2^n
    int ops = 1 + m * n;                  // 受操作次数限制的上界
    return limit < ops ? limit : ops;     // 取较小者
}
