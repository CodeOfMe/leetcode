// 378. Kth Smallest Element in a Sorted Matrix
#include "common.h"
class Solution {
public:
    // 忠实还原 Python：展平成一维，排序后取第 k-1 个元素
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        vector<int> flat;
        for (auto& row : matrix)
            for (int v : row) flat.push_back(v);
        sort(flat.begin(), flat.end());
        return flat[k - 1];
    }
};
