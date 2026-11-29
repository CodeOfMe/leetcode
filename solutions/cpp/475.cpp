// 475. Heaters
#include "common.h"
class Solution {
public:
    // 对供暖器排序后，对每个房屋二分查找最近的供暖器，取最大半径
    int findRadius(vector<int>& houses, vector<int>& heaters) {
        sort(heaters.begin(), heaters.end());
        int r = 0;
        for (int h : houses) {
            // bisect_left：第一个 >= h 的位置
            int ind = (int)(lower_bound(heaters.begin(), heaters.end(), h) - heaters.begin());
            if (ind == (int)heaters.size()) {
                r = max(r, h - heaters.back());
            } else if (ind == 0) {
                r = max(r, heaters[0] - h);
            } else {
                r = max(r, min(heaters[ind] - h, h - heaters[ind - 1]));
            }
        }
        return r;
    }
};
