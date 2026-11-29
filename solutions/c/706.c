// 706. Design HashMap
#include "common.h"

typedef struct {
    int* arr;
} MyHashMap;

// 初始化大小为 1000001 的数组，初值均为 -1
MyHashMap* myHashMapCreate() {
    MyHashMap* obj = (MyHashMap*)malloc(sizeof(MyHashMap));
    obj->arr = (int*)malloc(sizeof(int) * 1000001);
    for (int i = 0; i < 1000001; i++) obj->arr[i] = -1;
    return obj;
}

// 插入或更新键值对
void myHashMapPut(MyHashMap* obj, int key, int value) { obj->arr[key] = value; }

// 按键获取值，不存在返回 -1
int myHashMapGet(MyHashMap* obj, int key) { return obj->arr[key]; }

// 移除键及其值
void myHashMapRemove(MyHashMap* obj, int key) { obj->arr[key] = -1; }

void myHashMapFree(MyHashMap* obj) { free(obj->arr); free(obj); }
