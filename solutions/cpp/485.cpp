// 485. Max Consecutive Ones
#include "common.h"
class Solution {
public:
    // cons[0] 当前最大长度，cons[1] 当前连续 1 的长度
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int cons[2] = {0, 0};
        for (int num : nums) {
            if (num == 1) {
                cons[1] += 1;
            } else {
                cons[1] = 0;
            }
            cons[0] = max(cons[0], cons[1]);
        }
        return cons[0];
    }
};
