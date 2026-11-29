// 706. Design HashMap
#include "common.h"
class MyHashMap {
    vector<int> arr;
public:
    // 初始化大小为 1000001 的数组，初值均为 -1
    MyHashMap() : arr(1000001, -1) {}

    // 插入或更新键值对
    void put(int key, int value) { arr[key] = value; }

    // 按键获取值，不存在返回 -1
    int get(int key) { return arr[key]; }

    // 移除键及其值
    void remove(int key) { arr[key] = -1; }
};
