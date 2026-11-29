// 638. Shopping Offers
#include "common.h"

// 深度优先搜索：cur 为当前已花费，needs/needsSize 为剩余需求
static int dfs(int* price, int priceSize, int** special, int specialSize,
               int* specialColSize, int cur, int* needs, int needsSize) {
    // 不使用任何优惠券的直接购买成本
    int val = cur;
    for (int i = 0; i < needsSize; i++) val += price[i] * needs[i];

    // 遍历所有优惠券组合
    for (int s = 0; s < specialSize; s++) {
        int* sp = special[s];
        int cols = specialColSize[s];
        // 检查每种商品数量都不小于优惠券中要求的数量
        int ok = 1;
        for (int i = 0; i < needsSize; i++) {
            if (i < cols - 1 && needs[i] < sp[i]) { ok = 0; break; }
        }
        if (!ok) continue;
        int* nxt = (int*)malloc(sizeof(int) * needsSize);
        for (int i = 0; i < needsSize; i++) nxt[i] = needs[i] - sp[i];
        int cand = dfs(price, priceSize, special, specialSize, specialColSize,
                       cur + sp[cols - 1], nxt, needsSize);
        if (cand < val) val = cand;
        free(nxt);
    }
    return val;
}

int shoppingOffers(int* price, int priceSize, int** special, int specialSize,
                   int* specialColSize, int* needs, int needsSize) {
    return dfs(price, priceSize, special, specialSize, specialColSize, 0, needs, needsSize);
}
