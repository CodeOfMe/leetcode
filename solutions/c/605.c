// 605. Can Place Flowers
#include "common.h"

bool canPlaceFlowers(int* flowerbed, int flowerbedSize, int n) {
    // 剩余需要种植的花朵数
    int num = n;

    // 检查花坛长度小于等于1的情况
    if (flowerbedSize <= 1) {
        if ((num == 1 && flowerbedSize == 1 && flowerbed[0] == 0) || num == 0)
            return true;
        return false;
    }

    // 处理边界情况：在起始位置种植花朵
    if (flowerbed[0] == 0 && flowerbed[1] == 0) {
        flowerbed[0] = 1;
        num -= 1;
    }

    // 处理边界情况：在末尾位置种植花朵
    if (flowerbed[flowerbedSize - 1] == 0 && flowerbed[flowerbedSize - 2] == 0) {
        flowerbed[flowerbedSize - 1] = 1;
        num -= 1;
    }

    // 遍历花坛中间部分，尝试种植花朵
    for (int i = 1; i < flowerbedSize - 1; i++) {
        if (flowerbed[i] != 1 && flowerbed[i + 1] != 1 && flowerbed[i - 1] != 1) {
            flowerbed[i] = 1;
            num -= 1;
        }
    }

    // 检查是否成功种植了所有需要的花朵
    return num <= 0;
}
