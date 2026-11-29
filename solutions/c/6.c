// 6. Zigzag Conversion
#include "common.h"

char* convert(char* s, int numRows) {
    int n = (int)strlen(s);
    // 如果行数为 1 或大于等于字符串长度，则直接返回原字符串
    if (numRows == 1 || numRows >= n) {
        char* out = (char*)malloc(n + 1);
        memcpy(out, s, n + 1);
        return out;
    }

    // 逐行拼接，res[r] 保存第 r 行的字符
    char** res = (char**)malloc(sizeof(char*) * numRows);
    int* rlen = (int*)malloc(sizeof(int) * numRows);
    int* rowcap = (int*)malloc(sizeof(int) * numRows);
    for (int r = 0; r < numRows; r++) {
        rowcap[r] = n + 1;
        res[r] = (char*)malloc(rowcap[r]);
        res[r][0] = '\0';
        rlen[r] = 0;
    }

    int row = 0, direction = -1;  // 行索引与方向
    for (int i = 0; i < n; i++) {
        res[row][rlen[row]++] = s[i];  // 将当前字符添加到对应行
        if (row == 0 || row == numRows - 1) direction *= -1;  // 到达顶/底行时反向
        row += direction;
    }

    char* out = (char*)malloc(n + 1);
    int pos = 0;
    for (int r = 0; r < numRows; r++) {
        memcpy(out + pos, res[r], rlen[r]);
        pos += rlen[r];
        free(res[r]);  // 中间临时缓冲用完即释放
    }
    free(res); free(rlen); free(rowcap);
    out[pos] = '\0';
    return out;
}
