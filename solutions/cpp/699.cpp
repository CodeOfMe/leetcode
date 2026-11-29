// 699. Falling Squares
#include "common.h"
class Solution {
public:
    // 维护按左边界有序的位置数组 pos 与对应高度数组 height
    // 每个新方块用二分定位覆盖区间，取区间内最大高度加边长作为新高度
    vector<int> fallingSquares(vector<vector<int>>& positions) {
        vector<int> pos = {0};
        vector<int> height = {0};
        vector<int> res;
        int max_h = 0;

        for (auto& p : positions) {
            int left = p[0], side = p[1];
            // bisect_right(pos, left)
            int i = upper_bound(pos.begin(), pos.end(), left) - pos.begin();
            // bisect_left(pos, left + side)
            int j = lower_bound(pos.begin(), pos.end(), left + side) - pos.begin();
            int high = 0;
            if (i - 1 < j)
                high = *max_element(height.begin() + (i - 1), height.begin() + j);
            high += side;

            // pos[i:j] = [left, left+side]
            pos.erase(pos.begin() + i, pos.begin() + j);
            pos.insert(pos.begin() + i, {left, left + side});
            // height[i:j] = [high, height[j-1]]
            int lastH = height[j - 1];
            height.erase(height.begin() + i, height.begin() + j);
            height.insert(height.begin() + i, {high, lastH});

            max_h = max(max_h, high);
            res.push_back(max_h);
        }
        return res;
    }
};
