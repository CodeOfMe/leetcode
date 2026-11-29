// 1224. Maximum Equal Frequency
#include "common.h"

// 等价于 Python 的 Counter dic：键是频次（最多约 sqrt(2n) 个），值是该频次的数字个数。
// 为便于 C 实现，keys 数组保持升序（插入时后移），ksize 相当于 len(dic)。
static int keys[512];
static int dicv[512];
static int ksize;

// 查找频次键 f 的下标，找不到返回 -1
static int dic_find(int f) {
    for (int i = 0; i < ksize; i++) if (keys[i] == f) return i;
    return -1;
}

// dic[f] += 1；若键不存在则按升序插入
static void dic_inc(int f) {
    int p = dic_find(f);
    if (p >= 0) { dicv[p]++; return; }
    int i = 0;
    while (i < ksize && keys[i] < f) i++;
    for (int j = ksize; j > i; j--) { keys[j] = keys[j - 1]; dicv[j] = dicv[j - 1]; }
    keys[i] = f; dicv[i] = 1; ksize++;
}

// dic[f] -= 1；若值归零则删除该键（对应 Python 的 dic.pop）
static void dic_dec(int f) {
    int p = dic_find(f);
    dicv[p]--;
    if (dicv[p] == 0) {
        for (int j = p; j < ksize - 1; j++) { keys[j] = keys[j + 1]; dicv[j] = dicv[j + 1]; }
        ksize--;
    }
}

// 检查是否可以通过去掉最后一个元素使所有数字的出现次数相同，
// 或者只剩一个出现次数为 1 的独特数字
static bool okay(void) {
    if (ksize == 1 && (keys[0] == 1 || dicv[0] == 1)) return true;
    if (ksize == 2) {
        int c1 = keys[0], c2 = keys[1];   // sorted(dic.keys())
        if ((c2 - c1 == 1 && dicv[1] == 1) || (c1 == 1 && dicv[0] == 1)) return true;
    }
    return false;
}

int maxEqualFreq(int* nums, int numsSize) {
    int* cnt = (int*)calloc(100001, sizeof(int)); // cnt[num]: num 的出现次数
    ksize = 0;

    // cnt = Counter(nums); dic = Counter(cnt.values())
    for (int i = 0; i < numsSize; i++) cnt[nums[i]]++;
    for (int v = 1; v <= 100000; v++) {
        if (cnt[v] > 0) dic_inc(cnt[v]);
    }

    int l = numsSize;
    // 从右往左逐个移除元素，第一个满足 okay() 的前缀长度即为答案
    for (int idx = numsSize - 1; idx >= 0; idx--) {
        int num = nums[idx];
        if (okay()) { free(cnt); return l; }
        dic_dec(cnt[num]); // dic[cnt[num]] -= 1，归零则 pop
        cnt[num] -= 1;
        if (cnt[num] > 0) dic_inc(cnt[num]);
        l -= 1;
        if (okay()) { free(cnt); return l; }
    }
    free(cnt);
    return 0;
}
