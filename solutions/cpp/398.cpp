// 398. Random Pick Index
#include "common.h"

class RandomPickIndex {
    // 用字典存储每个数字及其出现过的下标集合；pick 时从目标值的下标集合里随机取一个
    unordered_map<int, vector<int>> indexes;

public:
    RandomPickIndex(vector<int>& nums) {
        for (int i = 0; i < (int)nums.size(); i++) {
            indexes[nums[i]].push_back(i);  // 将当前下标加入对应数字的集合
        }
    }

    int pick(int target) {
        const vector<int>& v = indexes[target];
        return v[rand() % v.size()];        // 从目标值的下标集合中随机选一个
    }
};
