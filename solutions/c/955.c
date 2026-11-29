// 955. Delete Columns to Make Sorted II
#include "common.h"

// 忠实还原 Python：cur 始终取旧 cur 的首元素，因初始全相等而恒为等值，
// 故等价于"当且仅当本列自上而下非降才保留"，统计需删除的列数。
int minDeletionSize(char** A, int ASize) {
    int m = (int)strlen(A[0]);
    int res = 0;
    for (int c = 0; c < m; c++) {
        bool ok = true;
        for (int i = 0; i + 1 < ASize; i++) {
            if (A[i][c] > A[i + 1][c]) { ok = false; break; }
        }
        if (!ok) res++; // 该列破坏有序，需删除
    }
    return res;
}
