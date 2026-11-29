// 1103. 分糖果 II
#include "common.h"
class Solution {
public:
    // 分糖果给指定人数，返回每个人的糖果数量列表
    vector<int> distributeCandies(int candies, int num_people) {
        // 初始化每个小孩的糖果数为0
        vector<int> res(num_people, 0);

        int i = 0;
        // 当剩余糖果大于0时继续分配
        while (candies > 0) {
            // 分配当前能拿的最大数量的糖果
            res[i % num_people] += min(candies, i + 1);
            // 更新索引i，表示下一个小孩
            i += 1;
            // 减少剩余糖果数
            candies -= min(candies, i);
        }

        return res;
    }
};
