// 120. Triangle
#include "common.h"

// 自顶向下逐层累加，每个位置取上一层左/右较小者，返回底行最小值
int minimumTotal(int** triangle, int triangleSize, int* triangleColSize) {
    int* prev = NULL;            // 上一层（已就地累加后的）行指针
    int prevLen = 0;
    for (int r = 0; r < triangleSize; r++) {
        int* tri = triangle[r];
        int len = triangleColSize[r];
        if (prev) {
            for (int i = 0; i < len; i++) {
                if (i >= prevLen) {
                    // 落在上一层右侧之外，只能从左上累加
                    tri[i] += prev[i - 1];
                } else if (i == 0) {
                    // 首元素只能累加上一层首元素
                    tri[i] += prev[0];
                } else {
                    // 取上一层左、右较小者累加
                    tri[i] += (prev[i - 1] < prev[i] ? prev[i - 1] : prev[i]);
                }
            }
        }
        prev = tri;
        prevLen = len;
    }
    // 返回最后一层的最小值
    int* last = triangle[triangleSize - 1];
    int lastLen = triangleColSize[triangleSize - 1];
    int m = last[0];
    for (int i = 1; i < lastLen; i++)
        if (last[i] < m) m = last[i];
    return m;
}
