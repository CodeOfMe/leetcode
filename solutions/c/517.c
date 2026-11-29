// 517. Super Washing Machines
#include "common.h"

// 求使所有机器水量相等的最小移动次数。
// target 为目标均值；若总量不能被机器数整除则无解返回 -1。
// 对每台机器 i：l 为左侧需要移出的水量，r 为右侧需要移出的水量，
// 答案取 max(res, l+r, l, r)。
int findMinMoves(int* machines, int machinesSize) {
    long long total = 0;
    for (int i = 0; i < machinesSize; i++) total += machines[i];
    int n = machinesSize;
    long long target = total / n;   // 机器水量非负，整除与 Python // 一致

    // 检查总量能否被机器数整除
    if (target * n != total) return -1;

    long long sm = 0, res = 0;
    for (int i = 0; i < n; i++) {
        long long l = target * i - sm;
        sm = sm + machines[i];
        long long r = target * (n - i - 1) - total + sm;
        // 更新最小移动次数
        long long m = l + r;
        if (l > m) m = l;
        if (r > m) m = r;
        if (m > res) res = m;
    }
    return (int)res;
}
