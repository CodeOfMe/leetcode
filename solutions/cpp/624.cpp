// 624. Maximum Distance in Arrays
#include "common.h"
class Solution {
public:
    int maxDistance(vector<vector<int>>& arrays) {
        // 首先按照每个数组的第一个元素进行排序
        sort(arrays.begin(), arrays.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        // 计算以第一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
        int d1 = INT_MIN;
        for (size_t i = 1; i < arrays.size(); i++)
            d1 = max(d1, arrays[i].back());
        d1 -= arrays[0][0];

        // 再次对数组进行排序，这次按照每个数组的最后一个元素进行排序
        sort(arrays.begin(), arrays.end(), [](const vector<int>& a, const vector<int>& b) {
            return a.back() < b.back();
        });
        // 计算以最后一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
        int minFirst = INT_MAX;
        for (size_t i = 0; i + 1 < arrays.size(); i++)
            minFirst = min(minFirst, arrays[i][0]);
        int d2 = arrays.back().back() - minFirst;

        // 返回两个最大距离中的较大值
        return max(d1, d2);
    }
};
