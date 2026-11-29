// 136. Single Number
#include "common.h"

// 用开放寻址哈希表模拟 Python 字典的增删：出现即插入，再次出现即删除，最后剩下的键就是结果。
// occupied 标记槽曾被占用（删除后不清空，避免破坏探测链），present 标记当前是否在集合中。
static long long hkey(int k) { return (long long)(k + 1000000007) % 8192; }

int singleNumber(int* nums, int numsSize) {
    int hk[8192]; char occ[8192], pres[8192];
    for (int i = 0; i < 8192; i++) { hk[i] = 0; occ[i] = 0; pres[i] = 0; }

    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        long long p = hkey(num);
        // 沿探测链查找该键（occupied 槽继续走，直到找到键或遇到从未占用的空槽）
        while (occ[p] && !(hk[p] == num && pres[p])) p = (p + 1) % 8192;
        if (occ[p] && hk[p] == num) {
            pres[p] = 0;                 // 已存在则删除
        } else {
            // 不存在则插入到第一个空槽
            long long q = hkey(num);
            while (occ[q] && pres[q]) q = (q + 1) % 8192;
            occ[q] = 1; pres[q] = 1; hk[q] = num;
        }
    }

    // 返回唯一 present 的键
    for (int i = 0; i < 8192; i++)
        if (occ[i] && pres[i]) return hk[i];
    return 0;
}
