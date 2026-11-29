// 381. Insert Delete GetRandom O(1) - Duplicates allowed
#include "common.h"
#include <stdlib.h>

// arr 存所有元素（含重复），pos 用开放寻址记录每个值对应的下标集合。
// 删除时把末尾元素移到被删下标，并维护两套下标集合，保证 O(1)。
typedef struct {
    int* arr;
    int size;
    int cap;
    // 值 -> 下标集合，用开放寻址 + 链式桶（线性数组下标）简化：
    // 这里用一个桶表，每桶存若干 (key, idx)。为简洁使用定长桶 + 链。
    struct Bucket* head[4096];
    int* rand_state;
} RandomizedCollection;

typedef struct Bucket {
    int key;
    int idx;
    struct Bucket* next;
} Bucket;

static unsigned int rc_hash(int k) { return (unsigned int)(k + 1000000007) % 4096; }

static bool rc_has(RandomizedCollection* obj, int key, int idx) {
    for (Bucket* b = obj->head[rc_hash(key)]; b; b = b->next)
        if (b->key == key && b->idx == idx) return true;
    return false;
}

static void rc_add(RandomizedCollection* obj, int key, int idx) {
    Bucket* b = (Bucket*)malloc(sizeof(Bucket));
    b->key = key; b->idx = idx;
    b->next = obj->head[rc_hash(key)];
    obj->head[rc_hash(key)] = b;
}

static void rc_del(RandomizedCollection* obj, int key, int idx) {
    Bucket** pp = &obj->head[rc_hash(key)];
    while (*pp) {
        if ((*pp)->key == key && (*pp)->idx == idx) {
            Bucket* d = *pp; *pp = d->next; free(d); return;
        }
        pp = &(*pp)->next;
    }
}

static bool rc_key_exists(RandomizedCollection* obj, int key) {
    for (Bucket* b = obj->head[rc_hash(key)]; b; b = b->next)
        if (b->key == key) return true;
    return false;
}

RandomizedCollection* randomizedCollectionCreate() {
    RandomizedCollection* obj = (RandomizedCollection*)malloc(sizeof(RandomizedCollection));
    obj->cap = 16;
    obj->arr = (int*)malloc(sizeof(int) * obj->cap);
    obj->size = 0;
    for (int i = 0; i < 4096; i++) obj->head[i] = NULL;
    return obj;
}

bool randomizedCollectionInsert(RandomizedCollection* obj, int val) {
    bool out = !rc_key_exists(obj, val);  // 插入前该值是否不存在
    if (obj->size == obj->cap) {
        obj->cap *= 2;
        obj->arr = (int*)realloc(obj->arr, sizeof(int) * obj->cap);
    }
    obj->arr[obj->size] = val;
    rc_add(obj, val, obj->size);
    obj->size++;
    return out;
}

bool randomizedCollectionRemove(RandomizedCollection* obj, int val) {
    // 找 val 的任一下标
    Bucket* found = NULL;
    for (Bucket* b = obj->head[rc_hash(val)]; b; b = b->next)
        if (b->key == val) { found = b; break; }
    if (!found) return false;
    int x = found->idx;
    int y = obj->arr[obj->size - 1];
    if (y != val) {
        rc_del(obj, val, x);
        rc_del(obj, y, obj->size - 1);
        rc_add(obj, y, x);
        obj->arr[x] = y;
    } else {
        rc_del(obj, val, obj->size - 1);
    }
    obj->size--;
    return true;
}

int randomizedCollectionGetRandom(RandomizedCollection* obj) {
    return obj->arr[rand() % obj->size];
}

void randomizedCollectionFree(RandomizedCollection* obj) {
    for (int i = 0; i < 4096; i++) {
        Bucket* b = obj->head[i];
        while (b) { Bucket* n = b->next; free(b); b = n; }
    }
    free(obj->arr);
    free(obj);
}
