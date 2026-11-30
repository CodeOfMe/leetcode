// 220. Contains Duplicate III
#include "common.h"

// 桶哈希：把每个数按桶大小 t+1 分桶，检查相邻桶内是否存在差值 <= t 的元素。
// 注意 Python 的 // 是向下取整，这里用 floor 除法对齐语义。
static long long floordiv(long long a, long long b) {
    long long q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) q -= 1;
    return q;
}

bool containsNearbyAlmostDuplicate(int* nums, int numsSize, int k, int t) {
    if (t < 0) return false;

    long long w = (long long)t + 1;  // 桶宽
    // 开放寻址线性探测哈希表，键为桶号，值为落入该桶的数值
    int cap = 8192;
    long long* keys = (long long*)malloc(sizeof(long long) * cap);
    long long* vals = (long long*)malloc(sizeof(long long) * cap);
    int* used = (int*)malloc(sizeof(int) * cap);
    for (int i = 0; i < cap; i++) used[i] = 0;

    for (int i = 0; i < numsSize; i++) {
        long long x = nums[i];
        long long m = floordiv(x, w);

        // 检查当前桶与相邻桶
        long long probes[3] = {m, m - 1, m + 1};
        for (int p = 0; p < 3; p++) {
            long long key = probes[p];
            long long pos = ((key % cap) + cap) % cap;
            while (used[pos]) {
                if (keys[pos] == key) {
                    long long v = vals[pos];
                    if (key == m) { free(keys); free(vals); free(used); return true; }
                    if (key == m - 1 && x - v <= t) { free(keys); free(vals); free(used); return true; }
                    if (key == m + 1 && v - x <= t) { free(keys); free(vals); free(used); return true; }
                    break;
                }
                pos = (pos + 1) % cap;
            }
        }

        // 将当前元素放入对应桶
        long long pos = ((m % cap) + cap) % cap;
        while (used[pos] && keys[pos] != m) pos = (pos + 1) % cap;
        used[pos] = 1; keys[pos] = m; vals[pos] = x;

        // 移除超出窗口范围的元素
        if (i >= k) {
            long long old = floordiv(nums[i - k], w);
            long long pos2 = ((old % cap) + cap) % cap;
            while (used[pos2] && keys[pos2] != old) pos2 = (pos2 + 1) % cap;
            if (used[pos2]) used[pos2] = 0;
        }
    }
    free(keys); free(vals); free(used);
    return false;
}
