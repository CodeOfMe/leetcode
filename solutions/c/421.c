// 421. 数组中两个数的最大异或值
#include "common.h"

// 用开放寻址线性探测哈希集合，忠实还原 Python 里前缀集合 O(n) 的解法
static long long phash(int k) { return ((long long)k + 1000000007LL) % 65536; }

int findMaximumXOR(int *nums, int numsSize) {
    int ans = 0;
    static int slot[65536];
    static int occ[65536];
    for (int bit = 30; bit >= 0; bit--) {
        // 将当前的 ans 左移一位，相当于在二进制表示中增加一个 0
        ans <<= 1;
        // 尝试将当前位设置为 1
        int attempt = ans | 1;
        // 使用集合存储前缀值
        for (int i = 0; i < 65536; i++) occ[i] = 0;
        for (int i = 0; i < numsSize; i++) {
            // 计算当前 x 在第 bit 位的前缀值
            int p = nums[i] >> bit;
            // 如果存在一个之前出现过的前缀，与尝试值异或后等于 ans，则更新结果
            int need = attempt ^ p;
            long long idx = phash(need);
            int found = 0;
            while (occ[idx]) {
                if (slot[idx] == need) { found = 1; break; }
                idx = (idx + 1) % 65536;
            }
            if (found) { ans = attempt; break; }
            // 将当前前缀添加到集合中
            long long q = phash(p);
            while (occ[q]) q = (q + 1) % 65536;
            slot[q] = p; occ[q] = 1;
        }
    }
    return ans;
}
