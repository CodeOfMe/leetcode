// 381. Insert Delete GetRandom O(1) - Duplicates allowed
#include "common.h"
class RandomizedCollection {
    // arr 存所有元素（含重复），pos 记录每个值对应的下标集合
    vector<int> arr;
    unordered_map<int, unordered_set<int>> pos;
public:
    RandomizedCollection() {}

    bool insert(int val) {
        bool out = pos.find(val) == pos.end();  // 插入前该值是否不存在
        arr.push_back(val);
        pos[val].insert((int)arr.size() - 1);   // 更新位置字典
        return out;
    }

    bool remove(int val) {
        if (pos.find(val) != pos.end()) {
            if (arr.back() != val) {
                // x: val 的某个下标, y: 末尾元素
                int y = arr.back();
                int x = *pos[val].begin();
                pos[val].erase(pos[val].begin());
                pos[y].erase((int)arr.size() - 1);
                pos[y].insert(x);
                arr[x] = y;
            } else {
                pos[val].erase((int)arr.size() - 1);
            }
            arr.pop_back();  // 移除末尾元素
            if (pos[val].empty()) pos.erase(val);
            return true;
        }
        return false;
    }

    int getRandom() {
        return arr[rand() % arr.size()];
    }
};
