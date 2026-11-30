// 944. Delete Columns to Sort
#include "common.h"
class Solution {
public:
    // 统计所有列中存在非递增情况的列数，即需要删除的最小列数
    int minDeletionSize(vector<string>& A) {
        int cols = A[0].size();
        int count = 0;
        for (int j = 0; j < cols; j++) {
            for (int i = 1; i < (int)A.size(); i++) {
                if (A[i][j] < A[i - 1][j]) { count++; break; }
            }
        }
        return count;
    }
};
