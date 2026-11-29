// 1053. Previous Permutation With One Swap
#include "common.h"

// 从右往左遍历，维护已扫描元素 (值, 下标) 的升序有序表 pre。
// 插入 (A[i], i) 后，若它前面还有元素，则该元素的值必严格小于 A[i]
// （相等值的下标都比 i 大，会排在后面），它就是可交换的候选，交换后退出。
int* prevPermOpt1(int* A, int ASize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * ASize);
    memcpy(res, A, sizeof(int) * ASize);

    int* pv = (int*)malloc(sizeof(int) * ASize); // 有序表的值
    int* pi = (int*)malloc(sizeof(int) * ASize); // 有序表的下标
    int len = 0;

    for (int i = ASize - 1; i >= 0; i--) {
        // 二分找插入位置（与 insort_left 一致：等值时插在前面）
        int lo = 0, hi = len;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (pv[mid] < res[i] || (pv[mid] == res[i] && pi[mid] < i)) hi = mid;
            else lo = mid + 1;
        }
        // 在 lo 处插入 (res[i], i)
        for (int t = len; t > lo; t--) { pv[t] = pv[t - 1]; pi[t] = pi[t - 1]; }
        pv[lo] = res[i]; pi[lo] = i; len++;

        if (lo > 0) { // 前面有更小元素，与其交换
            int j = pi[lo - 1];
            int tmp = res[i]; res[i] = res[j]; res[j] = tmp;
            break;
        }
    }
    free(pv); free(pi);
    *returnSize = ASize;
    return res;
}
