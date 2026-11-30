// 457. Circular Array Loop
#include "common.h"

// 忠实还原 Python 的"三遍集合传播"思路：
// loops[i][mode] 是一组下标集合，mode=0 表示正方向、mode=1 表示负方向。
// 三遍遍历后，若某个 i 出现在 loops[i][mode] 且它不是自环(i != (i+num)%n)，说明存在环。
bool circularArrayLoop(int* nums, int numsSize) {
    int n = numsSize;
    // loops[j][mode][k]: 下标 k 是否属于 loops[j][mode]。扁平化为 [j][mode][k]。
    bool* loops = (bool*)calloc((size_t)n * 2 * n, sizeof(bool));
    #define AT(j, mode, k) loops[((size_t)(j) * 2 + (mode)) * n + (k)]
    int src[n];  // 源集合快照
    for (int loop = 0; loop < 3; loop++) {
        for (int i = 0; i < n; i++) {
            int num = nums[i];
            int mode = (num > 0) ? 0 : 1;
            int dest = (int)(((long long)i + num) % n);
            if (dest < 0) dest += n;        // 对齐 Python 的非负取模
            if (loop == 2 && AT(i, mode, i) && i != dest) {
                free(loops);
                return true;
            }
            // 快照源集合 loops[i][mode]
            int cnt = 0;
            for (int k = 0; k < n; k++) if (AT(i, mode, k)) src[cnt++] = k;
            // loops[dest][mode] |= (源集合为空 ? {i} : 源集合)
            if (cnt == 0) {
                AT(dest, mode, i) = true;
            } else {
                for (int t = 0; t < cnt; t++) AT(dest, mode, src[t]) = true;
            }
        }
    }
    #undef AT
    free(loops);
    return false;
}
