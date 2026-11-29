// 599. Minimum Index Sum of Two Lists
#include "common.h"

static int index_of(char** list, int size, const char* item) {
    for (int i = 0; i < size; i++) {
        if (strcmp(list[i], item) == 0) return i;
    }
    return -1;
}

char** findRestaurant(char** list1, int list1Size, char** list2, int list2Size, int* returnSize) {
    // 存储公共餐厅名称及其索引和
    int cap = list1Size > 0 ? list1Size : 1;
    const char** names = (const char**)malloc(sizeof(char*) * (size_t)cap);
    int* sums = (int*)malloc(sizeof(int) * (size_t)cap);
    int n = 0;
    for (int i = 0; i < list1Size; i++) {
        int j = index_of(list2, list2Size, list1[i]); // 直接检查是否在第二个列表中
        if (j >= 0) {
            names[n] = list1[i];
            sums[n] = index_of(list1, list1Size, list1[i]) + j;
            n++;
        }
    }

    // 找到最小索引和
    int min_sum = INT_MAX;
    for (int i = 0; i < n; i++) if (sums[i] < min_sum) min_sum = sums[i];

    // 收集所有等于最小索引和的餐厅
    char** res = (char**)malloc(sizeof(char*) * (size_t)(n > 0 ? n : 1));
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (sums[i] == min_sum) res[cnt++] = strdup(names[i]);
    }
    *returnSize = cnt;
    free(names);
    free(sums);
    return res;
}
