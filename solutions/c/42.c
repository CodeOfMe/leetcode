// 42. Trapping Rain Water
#include "common.h"

int trap(int* height, int heightSize) {
    // 先用 left 记录每个位置左侧最高墙的高度，再反向遍历统计储水量
    int res = 0;
    int* left = (int*)malloc(sizeof(int) * (heightSize > 0 ? heightSize : 1));
    int l = 0;
    for (int i = 0; i < heightSize; i++) {
        left[i] = l;
        if (height[i] > l) l = height[i];
    }
    int r = 0;
    for (int i = heightSize - 1; i >= 0; i--) {
        int roof = left[i] < r ? left[i] : r;
        if (roof > height[i]) res += roof - height[i];
        if (height[i] > r) r = height[i];
    }
    free(left);
    return res;
}
