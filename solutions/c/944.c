// 944. Delete Columns to Sort
#include "common.h"

// 统计所有列中存在非递增情况的列数，即需要删除的最小列数
int minDeletionSize(char** A, int ASize) {
    int cols = (int)strlen(A[0]);
    int count = 0;
    for (int j = 0; j < cols; j++) {
        for (int i = 1; i < ASize; i++) {
            if (A[i][j] < A[i - 1][j]) { count++; break; }
        }
    }
    return count;
}
