// 977. Squares of a Sorted Array
#include "common.h"
class Solution {
public:
    vector<int> sortedSquares(vector<int>& A) {
        // 每个元素平方后排序
        vector<int> res;
        for (int x : A) res.push_back(x * x);
        sort(res.begin(), res.end());
        return res;
    }
};
