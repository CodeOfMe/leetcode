// 380. Insert Delete GetRandom O(1)
#include "common.h"
#include <stdlib.h>
#include <time.h>

// 用动态数组 nums 存值，配合开放寻址哈希 ind 记录每个值在 nums 中的下标。
// 删除时把最后一个元素移到被删位置，保证 O(1)。
typedef struct {
    int* nums;
    int size;
    int cap;
    // 哈希表（开放寻址线性探测）：key[] 存值，val[] 存下标+1（0 表示空槽）
    int key[8192];
    int val[8192];
} RandomizedSet;

static unsigned int rs_hash(int k) { return (unsigned int)(k + 1000000007) % 8192; }

RandomizedSet* randomizedSetCreate() {
    RandomizedSet* obj = (RandomizedSet*)malloc(sizeof(RandomizedSet));
    obj->cap = 16;
    obj->nums = (int*)malloc(sizeof(int) * obj->cap);
    obj->size = 0;
    for (int i = 0; i < 8192; i++) obj->val[i] = 0;
    return obj;
}

bool randomizedSetInsert(RandomizedSet* obj, int val) {
    unsigned int p = rs_hash(val);
    while (obj->val[p] != 0) {
        if (obj->key[p] == val) return false;
        p = (p + 1) % 8192;
    }
    if (obj->size == obj->cap) {
        obj->cap *= 2;
        obj->nums = (int*)realloc(obj->nums, sizeof(int) * obj->cap);
    }
    obj->nums[obj->size] = val;
    obj->key[p] = val;
    obj->val[p] = obj->size + 1;
    obj->size++;
    return true;
}

bool randomizedSetRemove(RandomizedSet* obj, int val) {
    unsigned int p = rs_hash(val);
    while (obj->val[p] != 0) {
        if (obj->key[p] == val) break;
        p = (p + 1) % 8192;
    }
    if (obj->val[p] == 0) return false;
    int ind = obj->val[p] - 1;
    int last = obj->nums[obj->size - 1];
    obj->nums[ind] = last;
    // 更新 last 的下标
    unsigned int q = rs_hash(last);
    while (obj->val[q] != 0) {
        if (obj->key[q] == last) { obj->val[q] = ind + 1; break; }
        q = (q + 1) % 8192;
    }
    obj->val[p] = 0;  // 删除 val 的槽
    obj->size--;
    return true;
}

int randomizedSetGetRandom(RandomizedSet* obj) {
    return obj->nums[rand() % obj->size];
}

void randomizedSetFree(RandomizedSet* obj) {
    free(obj->nums);
    free(obj);
}
