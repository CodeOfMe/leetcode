// 898. Bitwise ORs of Subarrays
#include "common.h"

// 在去重数组 arr(*cnt) 中加入 v（线性查重）
static void addUnique(int* arr, int* cnt, int v) {
    for (int i = 0; i < *cnt; i++) if (arr[i] == v) return;
    arr[(*cnt)++] = v;
}

int subarrayBitwiseORs(int* A, int ASize) {
    int max = ASize * 32 + 1;
    int* nums = (int*)malloc(sizeof(int) * max);          // 所有子数组 OR 的去重集合
    int numsCnt = 0;
    int* pre = (int*)malloc(sizeof(int) * 64);            // 以“上一个元素”结尾的 OR 值去重集
    int* cur = (int*)malloc(sizeof(int) * 64);
    int preCnt = 0;
    for (int idx = 0; idx < ASize; idx++) {
        int a = A[idx];
        int curCnt = 0;
        addUnique(cur, &curCnt, a);                       // 起始元素 {a}
        for (int i = 0; i < preCnt; i++)                  // 与前一状态各值 OR：{num | a}
            addUnique(cur, &curCnt, pre[i] | a);
        for (int i = 0; i < curCnt; i++)                  // nums |= cur
            addUnique(nums, &numsCnt, cur[i]);
        for (int i = 0; i < curCnt; i++) pre[i] = cur[i]; // pre = cur
        preCnt = curCnt;
    }
    free(nums); free(pre); free(cur);
    return numsCnt;
}
