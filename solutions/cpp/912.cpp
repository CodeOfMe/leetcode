// 912. Sort an Array
#include "common.h"

class Solution {
public:
    // 随机选枢轴做三路快排，对应 Python 里 random.choice + lt/eq/gt 分治
    vector<int> sortArray(vector<int>& nums) {
        qs(nums, 0, (int)nums.size() - 1);
        return nums;
    }

private:
    void qs(vector<int>& a, int lo, int hi) {
        if (lo >= hi) return;
        int pivot = a[lo + rand() % (hi - lo + 1)];
        int l = lo, i = lo, g = hi;
        while (i <= g) {
            if (a[i] < pivot) swap(a[l++], a[i++]);
            else if (a[i] > pivot) swap(a[g--], a[i]);
            else i++;
        }
        qs(a, lo, l - 1);
        qs(a, g + 1, hi);
    }
};
