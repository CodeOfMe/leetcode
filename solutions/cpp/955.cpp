// 955. Delete Columns to Make Sorted II
#include "common.h"
class Solution {
public:
    int minDeletionSize(vector<string>& A) {
        // 忠实还原 Python：cur 恒为等值，故列自删当且仅当该列自上而下非降被破坏
        int m = A[0].size();
        int res = 0;
        for (int c = 0; c < m; c++) {
            for (int i = 0; i + 1 < (int)A.size(); i++)
                if (A[i][c] > A[i + 1][c]) { res++; break; } // 该列破坏有序
        }
        return res;
    }
};
