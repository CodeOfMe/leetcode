// 887. Super Egg Drop
#include "common.h"

// 动态规划：floors[e] 表示用 e 个鸡蛋、当前尝试次数下能检查的最大层数。
// 每次尝试次数 +1，逆序更新各鸡蛋数对应的可覆盖层数，直到覆盖 N 层。
int superEggDrop(int k, int n) {
    int drops = 0;
    int *floors = (int*)malloc(sizeof(int) * (k + 1));
    for (int i = 0; i <= k; i++) floors[i] = 0;

    while (floors[k] < n) {
        // 对每个鸡蛋数 eggs，从 k 到 1 逆序更新
        for (int eggs = k; eggs >= 1; eggs--)
            floors[eggs] += 1 + floors[eggs - 1];
        drops += 1;
    }

    free(floors);
    return drops;
}
