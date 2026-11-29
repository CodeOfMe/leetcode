// 384. Shuffle an Array
#include "common.h"
#include <stdlib.h>

// arr 用于后续操作，org 保存原始配置；reset 恢复原样，shuffle 用 Fisher-Yates 打乱
typedef struct {
    int* arr;
    int* org;
    int size;
} Solution;

Solution* solutionCreate(int* nums, int numsSize) {
    Solution* obj = (Solution*)malloc(sizeof(Solution));
    obj->size = numsSize;
    obj->arr = (int*)malloc(sizeof(int) * numsSize);
    obj->org = (int*)malloc(sizeof(int) * numsSize);
    for (int i = 0; i < numsSize; i++) { obj->arr[i] = nums[i]; obj->org[i] = nums[i]; }
    return obj;
}

int* solutionReset(Solution* obj, int* returnSize) {
    for (int i = 0; i < obj->size; i++) obj->arr[i] = obj->org[i];  // 恢复原始配置
    *returnSize = obj->size;
    return obj->arr;
}

int* solutionShuffle(Solution* obj, int* returnSize) {
    for (int i = obj->size - 1; i > 0; i--) {  // Fisher-Yates 洗牌
        int j = rand() % (i + 1);
        int t = obj->arr[i]; obj->arr[i] = obj->arr[j]; obj->arr[j] = t;
    }
    *returnSize = obj->size;
    return obj->arr;
}

void solutionFree(Solution* obj) {
    free(obj->arr);
    free(obj->org);
    free(obj);
}
