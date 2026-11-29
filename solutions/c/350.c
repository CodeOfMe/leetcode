// 350. Intersection of three arrays (忠实移植 python3/350.py)
// Python 用 Counter 求三对多重集交集 (1&2)+(2&3)+(1&3) 拼接，这里用开放寻址哈希表还原
#include "common.h"

static unsigned int hsh(int k) { return (unsigned int)k % 8192u; }

// 在开放寻址哈希表中定位 key 的槽位（cnt==0 表示空槽）
static int find_slot(int* key, int* cnt, int k) {
    unsigned int p = hsh(k);
    while (cnt[p] != 0 && key[p] != k) p = (p + 1) % 8192u;
    return (int)p;
}

// 计算 A 与 B 的多重集交集（每个元素出现 min(countA,countB) 次），追加到 out
static void pairwise(int* A, int na, int* B, int nb, int* out, int* outn) {
    int key[8192];
    int cnt[8192];
    memset(cnt, 0, sizeof(cnt));
    for (int i = 0; i < na; i++) {
        int p = find_slot(key, cnt, A[i]);
        if (cnt[p] == 0) key[p] = A[i];
        cnt[p]++;
    }
    for (int i = 0; i < nb; i++) {
        int p = find_slot(key, cnt, B[i]);
        if (cnt[p] > 0) { out[(*outn)++] = B[i]; cnt[p]--; }
    }
}

int* intersect(int* nums1, int nums1Size, int* nums2, int nums2Size,
               int* nums3, int nums3Size, int* returnSize) {
    int cap = nums1Size + nums2Size + nums3Size;
    int* res = (int*)malloc(sizeof(int) * (cap > 0 ? cap : 1));
    int n = 0;
    pairwise(nums1, nums1Size, nums2, nums2Size, res, &n);
    pairwise(nums2, nums2Size, nums3, nums3Size, res, &n);
    pairwise(nums1, nums1Size, nums3, nums3Size, res, &n);
    *returnSize = n;
    return res;
}
