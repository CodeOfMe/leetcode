// 386. Lexicographical Numbers
#include "common.h"
#include <stdio.h>

static int cmp_str_int(const void* a, const void* b) {
    char sa[16], sb[16];
    sprintf(sa, "%d", *(const int*)a);
    sprintf(sb, "%d", *(const int*)b);
    return strcmp(sa, sb);
}

// 忠实还原 Python：把 1..n 转成字符串按字典序排序，再转回整数
int* lexicalOrder(int n, int* returnSize) {
    int* nums = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) nums[i] = i + 1;
    qsort(nums, n, sizeof(int), cmp_str_int);
    *returnSize = n;
    return nums;
}
