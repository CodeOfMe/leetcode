// 279. Perfect Squares
#include "common.h"

// 忠实还原 Python 的集合式 BFS：把当前边界集合中每个和加上所有平方数得到下一层，
// 去掉本层已出现的值。这里用「已访问布尔数组」做去重（比原式的 -q 更强，结果一致），
// 并只保留不超过 n 的和（更大的和永远凑不出 n，可安全剪枝，原 Python 依赖同样事实收敛）。
int numSquares(int n) {
    if (n <= 0) return 0;

    int rootN = (int)sqrt((double)n);
    while ((rootN + 1) * (rootN + 1) <= n) rootN++;  // 修正浮点误差
    while (rootN * rootN > n) rootN--;

    int* coins = (int*)malloc(sizeof(int) * (rootN > 0 ? rootN : 1));
    int* seen = (int*)calloc(n + 1, sizeof(int));
    int* cur = (int*)malloc(sizeof(int) * (n + 1));
    int* nxt = (int*)malloc(sizeof(int) * (n + 1));

    int cn = 0;
    for (int i = 1; i <= rootN; i++) {          // 第一层：所有平方数
        coins[cn] = i * i;
        seen[coins[cn]] = 1;
        cur[cn] = coins[cn];
        cn++;
    }

    int curN = cn, move = 1;
    for (int i = 0; i < curN; i++)               // 目标恰为平方数
        if (cur[i] == n) { free(coins); free(seen); free(cur); free(nxt); return move; }

    while (curN > 0) {
        int nxtN = 0;
        move++;
        for (int i = 0; i < curN; i++) {
            int sm = cur[i];
            for (int j = 0; j < cn; j++) {
                int v = sm + coins[j];
                if (v > n) break;                // coins 递增，剪枝
                if (v == n) { free(coins); free(seen); free(cur); free(nxt); return move; }
                if (!seen[v]) { seen[v] = 1; nxt[nxtN++] = v; }
            }
        }
        int* tmp = cur; cur = nxt; nxt = tmp; curN = nxtN;
    }

    free(coins); free(seen); free(cur); free(nxt);
    return move;  // 四平方和定理保证 move <= 4
}
