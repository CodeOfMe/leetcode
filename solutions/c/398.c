// 398. Random Pick Index
#include "common.h"
#include <stdlib.h>
#include <string.h>

// 初始化：用哈希表存储每个数字及其出现过的下标集合；
// pick：从目标值的下标集合里随机取一个。
#define RPI_TBL 65536

typedef struct {
    int key;      // 数字
    int* idxs;    // 该数字出现过的下标数组
    int len;      // 下标个数
    int cap;      // 下标数组容量
    int used;     // 槽位是否已占用
} RpiBucket;

typedef struct {
    RpiBucket b[RPI_TBL];
} RandomPickIndex;

static unsigned int rpi_hash(int k) {
    unsigned long long h = (unsigned long long)(unsigned int)k * 11400714819323198485ULL;
    return (unsigned int)(h >> 48) % RPI_TBL;
}

// 找到 key 对应的槽位（线性探测开放寻址）
static RpiBucket* rpi_slot(RandomPickIndex* obj, int key) {
    unsigned int p = rpi_hash(key);
    while (obj->b[p].used && obj->b[p].key != key) p = (p + 1) % RPI_TBL;
    return &obj->b[p];
}

RandomPickIndex* randomPickIndexCreate(int* nums, int numsSize) {
    RandomPickIndex* obj = (RandomPickIndex*)calloc(RPI_TBL, sizeof(RpiBucket));
    for (int i = 0; i < numsSize; i++) {
        RpiBucket* bk = rpi_slot(obj, nums[i]);
        if (!bk->used) {
            bk->used = 1;
            bk->key = nums[i];
            bk->cap = 4;
            bk->len = 0;
            bk->idxs = (int*)malloc(sizeof(int) * bk->cap);
        }
        if (bk->len == bk->cap) {           // 容量翻倍
            bk->cap *= 2;
            bk->idxs = (int*)realloc(bk->idxs, sizeof(int) * bk->cap);
        }
        bk->idxs[bk->len++] = i;            // 记录当前下标
    }
    return obj;
}

int randomPickIndexPick(RandomPickIndex* obj, int target) {
    RpiBucket* bk = rpi_slot(obj, target);
    return bk->idxs[rand() % bk->len];      // 从目标值的下标集合中随机选一个
}

void randomPickIndexFree(RandomPickIndex* obj) {
    for (int i = 0; i < RPI_TBL; i++) {
        if (obj->b[i].used) free(obj->b[i].idxs);
    }
    free(obj);
}
