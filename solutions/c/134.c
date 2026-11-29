// 134. Gas Station
#include "common.h"

// 贪心：累计油量 cur，一旦为负则从下一站重新开始；最后用总油量判断能否成环
int canCompleteCircuit(int* gas, int gasSize, int* cost, int costSize) {
    int cur = 0, index = 0;
    long long sumGas = 0, sumCost = 0;

    // 遍历每个站，累计净油量
    for (int i = 0; i < gasSize; i++) {
        cur += gas[i] - cost[i];
        sumGas += gas[i];
        sumCost += cost[i];
        // 一旦当前余额为负，重置并从下一站出发
        if (cur < 0) { cur = 0; index = i + 1; }
    }

    // 起点合法且总油量不小于总成本，则返回起点，否则 -1
    return (index < gasSize && sumGas >= sumCost) ? index : -1;
}
