// 315. Count of Smaller Numbers After Self
#include "common.h"

class Solution {
public:
    // Faithful port of the bisect solution: keep a sorted list r, insert from right to left,
    // and the insertion position is the count of seen (right-side) values smaller than it. O(n^2).
    vector<int> countSmaller(vector<int>& nums) {
        vector<int> r;   // Sorted list of seen values
        // Traverse from back to front, keeping relative order during insertion sort
        for (int i = (int)nums.size() - 1; i >= 0; i--) {
            // bisect.insort: find the insertion point and insert there
            auto pos = lower_bound(r.begin(), r.end(), nums[i]);
            r.insert(pos, nums[i]);
            // bisect_left: the new position index is the count of smaller elements
            nums[i] = (int)(lower_bound(r.begin(), r.end(), nums[i]) - r.begin());
        }
        return nums;
    }
};
