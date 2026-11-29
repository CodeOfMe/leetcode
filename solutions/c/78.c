// 78. Subsets
#include "common.h"

// 迭代倍增：每来一个元素，把已有子集各加上新元素，生成新子集
int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int total = 1 << numsSize;
    int** res = (int**)malloc(sizeof(int*) * total);
    *returnColumnSizes = (int*)malloc(sizeof(int) * total);
    int count = 1;
    res[0] = (int*)malloc(sizeof(int));
    (*returnColumnSizes)[0] = 0;
    for (int idx = 0; idx < numsSize; idx++) {
        int cur = count;
        for (int i = 0; i < cur; i++) {
            int len = (*returnColumnSizes)[i];
            int* sub = (int*)malloc(sizeof(int) * (len + 1));
            for (int k = 0; k < len; k++) sub[k] = res[i][k];
            sub[len] = nums[idx];
            res[count] = sub;
            (*returnColumnSizes)[count] = len + 1;
            count++;
        }
    }
    *returnSize = count;
    return res;
}
