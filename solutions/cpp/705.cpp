// 705. Design HashSet
#include "common.h"
class MyHashSet {
    vector<bool> arr;
public:
    // 初始化大小为 1000001 的布尔数组，初值均为 false
    MyHashSet() : arr(1000001, false) {}

    // 添加一个键
    void add(int key) { arr[key] = true; }

    // 移除一个键
    void remove(int key) { arr[key] = false; }

    // 判断是否包含某个键
    bool contains(int key) { return arr[key]; }
};
