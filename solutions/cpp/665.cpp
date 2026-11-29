// 665. Non-decreasing Array
#include "common.h"
class Solution {
public:
    // 找到首个 nums[i] > nums[i+1]，尝试两种修正，都失败则返回 false
    static bool isSorted(vector<int>& a) {
        for (int i = 0; i + 1 < (int)a.size(); i++) if (a[i] > a[i + 1]) return false;
        return true;
    }
    bool checkPossibility(vector<int>& nums) {
        for (int i = 0; i + 1 < (int)nums.size(); i++) {
            if (nums[i] > nums[i + 1]) {
                vector<int> mod1 = nums, mod2 = nums;
                mod1[i] = nums[i + 1];
                mod2[i + 1] = nums[i];
                if (!isSorted(mod1) && !isSorted(mod2)) return false;
            }
        }
        return true;
    }
};
