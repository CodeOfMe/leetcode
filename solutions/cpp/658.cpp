// 658. Find K Closest Elements
#include "common.h"
class Solution {
public:
    // 找到插入位置后向两侧扩展，比较与 x 的距离选出 k 个最近元素
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        int n = arr.size();
        int ind = lower_bound(arr.begin(), arr.end(), x) - arr.begin();

        if (ind > 0 && ind < n && x - arr[ind - 1] < arr[ind] - x) ind--;

        int l = ind, r = ind + 1;
        for (int t = 0; t < k - 1; t++) {
            if (r >= n || (l > 0 && x - arr[l - 1] <= arr[r] - x)) l--;
            else r++;
        }
        return vector<int>(arr.begin() + l, arr.begin() + r);
    }
};
