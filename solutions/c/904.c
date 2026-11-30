// 904. Fruit Into Baskets
#include "common.h"

// 滑动窗口：last 记录每种水果最后出现的位置。
// 当已记录 2 种水果且当前水果是新种类时，丢弃最后出现最早的那种，
// 左指针 i 移到该位置之后。res 取窗口最大长度。
int totalFruit(int* tree, int treeSize) {
    int res = 0, i = 0;
    // 用两个槽模拟最多 2 种水果的 {值, 最后位置}
    int key[2] = {-1, -1};
    int pos[2] = {-1, -1};
    int kinds = 0;

    for (int j = 0; j < treeSize; j++) {
        int val = tree[j];
        int slot = -1;
        for (int t = 0; t < kinds; t++) if (key[t] == val) { slot = t; break; }

        if (kinds == 2 && slot == -1) {
            // 当前水果未在字典中：取最后出现最早的那种
            int pre = pos[0] < pos[1] ? pos[0] : pos[1];
            int drop = pos[0] < pos[1] ? 0 : 1;
            i = pre + 1;
            // 移除该种水果（把另一种挪到槽 0）
            int keep = 1 - drop;
            key[0] = key[keep]; pos[0] = pos[keep];
            kinds = 1;
        }
        // 更新当前水果的位置
        if (slot == -1) { key[kinds] = val; pos[kinds] = j; }
        else { pos[slot] = j; }

        if (j - i + 1 > res) res = j - i + 1;
    }
    return res;
}
