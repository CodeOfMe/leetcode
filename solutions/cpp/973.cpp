// 973. K Closest Points to Origin
#include "common.h"
class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        // 按到原点距离平方排序，取前 k 个
        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) {
            return (long long)a[0] * a[0] + (long long)a[1] * a[1] <
                   (long long)b[0] * b[0] + (long long)b[1] * b[1];
        });
        return vector<vector<int>>(points.begin(), points.begin() + k);
    }
};
