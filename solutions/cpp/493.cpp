// 493. Reverse Pairs
#include "common.h"
class Solution {
    long long res = 0;

    // 合并排序并统计逆序对：对每个 r in right，
    // add = len(left) - lower_bound(left, 2*r)，一旦 add 为 0 即 break。
    vector<long long> mergeSort(vector<long long>& nums, int lo, int hi) {
        int n = hi - lo;
        if (n <= 1) {
            vector<long long> out;
            for (int i = lo; i < hi; i++) out.push_back(nums[i]);
            return out;
        }
        int mid = lo + n / 2;
        vector<long long> left = mergeSort(nums, lo, mid);
        vector<long long> right = mergeSort(nums, mid, hi);

        for (auto& r : right) {
            long long t = 2 * r;
            int add = (int)left.size() - (int)(lower_bound(left.begin(), left.end(), t) - left.begin());
            if (!add) break;
            res += add;
        }
        vector<long long> out;
        std::merge(left.begin(), left.end(), right.begin(), right.end(), back_inserter(out));
        return out;
    }

public:
    int reversePairs(vector<int>& nums) {
        res = 0;
        vector<long long> v(nums.begin(), nums.end());
        mergeSort(v, 0, (int)v.size());
        return (int)res;
    }
};
