// 380. Insert Delete GetRandom O(1)
#include "common.h"
class RandomizedSet {
    // nums 存值，ind 记录每个值在 nums 中的下标；删除时用末尾元素覆盖目标
    vector<int> nums;
    unordered_map<int, int> ind;
public:
    RandomizedSet() {}

    bool insert(int val) {
        if (ind.count(val)) return false;
        nums.push_back(val);
        ind[val] = (int)nums.size() - 1;
        return true;
    }

    bool remove(int val) {
        if (!ind.count(val)) return false;
        int i = ind[val], last = nums.back();
        nums[i] = last;
        ind[last] = i;
        nums.pop_back();
        ind.erase(val);
        return true;
    }

    int getRandom() {
        return nums[rand() % nums.size()];
    }
};
