// 1139. Largest 1-Bordered Square
#include "common.h"

// top[i][j]: 位置 (i,j) 上方连续 1 的数量（含自身）
// left[i][j]: 位置 (i,j) 左方连续 1 的数量（含自身）
// 倒序枚举边长 r，检查四条边是否都 >= r。
int largest1BorderedSquare(int** A, int ASize, int* AColSize) {
    int m = ASize, n = AColSize[0];
    int** top = (int**)malloc(sizeof(int*) * m);
    int** left = (int**)malloc(sizeof(int*) * m);
    for (int i = 0; i < m; i++) {
        top[i] = (int*)malloc(sizeof(int) * n);
        left[i] = (int*)malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++) { top[i][j] = A[i][j]; left[i][j] = A[i][j]; }
    }
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (A[i][j]) {
                if (i) top[i][j] = top[i - 1][j] + 1;
                if (j) left[i][j] = left[i][j - 1] + 1;
            }
    int answer = 0;
    for (int r = (m < n ? m : n); r >= 1; r--) {
        for (int i = 0; i <= m - r; i++) {
            for (int j = 0; j <= n - r; j++) {
                int mn = top[i + r - 1][j];
                if (top[i + r - 1][j + r - 1] < mn) mn = top[i + r - 1][j + r - 1];
                if (left[i][j + r - 1] < mn) mn = left[i][j + r - 1];
                if (left[i + r - 1][j + r - 1] < mn) mn = left[i + r - 1][j + r - 1];
                if (mn >= r) { answer = r * r; goto done; }
            }
        }
    }
done:
    for (int i = 0; i < m; i++) { free(top[i]); free(left[i]); }
    free(top); free(left);
    return answer;
}
