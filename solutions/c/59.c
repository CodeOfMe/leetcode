// 59. Spiral Matrix II
#include "common.h"

// 按螺旋顺序填充 1..n*n
int** generateMatrix(int n, int* returnSize, int** returnColumnSizes) {
    int** matrix = (int**)malloc(sizeof(int*) * n);
    for (int a = 0; a < n; a++) {
        matrix[a] = (int*)calloc(n, sizeof(int));
    }
    int num = 1, i = 0, j = 0;
    char dir = 'r';  // r右 d下 l左 u上
    while (i >= 0 && i < n && j >= 0 && j < n && matrix[i][j] == 0) {
        matrix[i][j] = num++;
        if (dir == 'r') {
            if (j + 1 < n && matrix[i][j + 1] == 0) j = j + 1; else { i = i + 1; dir = 'd'; }
        } else if (dir == 'd') {
            if (i + 1 < n && matrix[i + 1][j] == 0) i = i + 1; else { j = j - 1; dir = 'l'; }
        } else if (dir == 'l') {
            if (j > 0 && matrix[i][j - 1] == 0) j = j - 1; else { i = i - 1; dir = 'u'; }
        } else {
            if (i > 0 && matrix[i - 1][j] == 0) i = i - 1; else { j = j + 1; dir = 'r'; }
        }
    }
    *returnSize = n;
    *returnColumnSizes = (int*)malloc(sizeof(int) * n);
    for (int a = 0; a < n; a++) (*returnColumnSizes)[a] = n;
    return matrix;
}
