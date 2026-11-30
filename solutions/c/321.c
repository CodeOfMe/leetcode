// 321. Create Maximum Number
#include "common.h"

// 比较 a[i:] 与 b[j:] 的字典序，返回 >=0 表示 a[i:] >= b[j:]
static int lex_cmp(const int* a, int i, int na, const int* b, int j, int nb) {
    while (i < na && j < nb) {
        if (a[i] > b[j]) return 1;
        if (a[i] < b[j]) return -1;
        i++; j++;
    }
    if (i < na) return 1;   // 前缀相同，更长者更大
    if (j < nb) return -1;
    return 0;
}

// 从 arr 贪心选出长度为 l 的最大字典序子序列
static int* make_arr(const int* arr, int n, int l) {
    int* res = (int*)malloc(sizeof(int) * (l > 0 ? l : 1));
    int i = 0;
    for (int r = l - 1; r >= 0; r--) {
        int end = n - r; // 搜索窗口 [i, end)，保证后面还够选 r 个
        int best = i;
        for (int j = i + 1; j < end; j++) {
            if (arr[j] > arr[best]) best = j; // 严格 > 保证并列时取最左
        }
        res[l - 1 - r] = arr[best];
        i = best + 1;
    }
    return res;
}

// 合并两个数组，使结果字典序最大
static int* merge_arr(const int* a, int na, const int* b, int nb) {
    int* res = (int*)malloc(sizeof(int) * (na + nb > 0 ? na + nb : 1));
    int i = 0, j = 0, t = 0;
    while (i < na && j < nb) {
        if (lex_cmp(a, i, na, b, j, nb) >= 0) res[t++] = a[i++];
        else res[t++] = b[j++];
    }
    while (i < na) res[t++] = a[i++];
    while (j < nb) res[t++] = b[j++];
    return res;
}

int* maxNumber(int* nums1, int nums1Size, int* nums2, int nums2Size, int k, int* returnSize) {
    int* best = NULL;
    // 枚举从 nums1 取 m 个、从 nums2 取 k-m 个的所有组合
    for (int m = 0; m <= k; m++) {
        if (m > nums1Size || k - m > nums2Size) continue;
        int* a1 = make_arr(nums1, nums1Size, m);
        int* a2 = make_arr(nums2, nums2Size, k - m);
        int* merged = merge_arr(a1, m, a2, k - m);
        free(a1); free(a2);
        if (best == NULL || lex_cmp(merged, 0, k, best, 0, k) > 0) {
            free(best);
            best = merged;
        } else {
            free(merged);
        }
    }
    *returnSize = k;
    return best;
}
