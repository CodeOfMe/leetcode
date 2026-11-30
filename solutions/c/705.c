// 705. Design HashSet
#include "common.h"

typedef struct {
    bool* arr;
} MyHashSet;

// 初始化大小为 1000001 的布尔数组，初值均为 false
MyHashSet* myHashSetCreate() {
    MyHashSet* obj = (MyHashSet*)malloc(sizeof(MyHashSet));
    obj->arr = (bool*)calloc(1000001, sizeof(bool));
    return obj;
}

// 添加一个键
void myHashSetAdd(MyHashSet* obj, int key) { obj->arr[key] = true; }

// 移除一个键
void myHashSetRemove(MyHashSet* obj, int key) { obj->arr[key] = false; }

// 判断是否包含某个键
bool myHashSetContains(MyHashSet* obj, int key) { return obj->arr[key]; }

void myHashSetFree(MyHashSet* obj) { free(obj->arr); free(obj); }
