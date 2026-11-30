// 881. Boats to Rescue People
#include "common.h"
class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        // 排序后双指针配对
        sort(people.begin(), people.end());
        int l = 0, r = (int)people.size() - 1, cnt = 0;
        while (l <= r) {
            if (l != r && people[l] + people[r] > limit) {
                // 最轻与最重超限，重的单独一艘
                r--;
            } else {
                l++;
                r--;
            }
            cnt++;
        }
        return cnt;
    }
};
