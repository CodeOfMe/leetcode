// 605. Can Place Flowers
#include "common.h"
class Solution {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {
        // 剩余需要种植的花朵数
        int num = n;
        int sz = (int)flowerbed.size();

        // 检查花坛长度小于等于1的情况
        if (sz <= 1) {
            if ((num == 1 && sz == 1 && flowerbed[0] == 0) || num == 0)
                return true;
            return false;
        }

        // 处理边界情况：在起始位置种植花朵
        if (flowerbed[0] == 0 && flowerbed[1] == 0) {
            flowerbed[0] = 1;
            num -= 1;
        }

        // 处理边界情况：在末尾位置种植花朵
        if (flowerbed[sz - 1] == 0 && flowerbed[sz - 2] == 0) {
            flowerbed[sz - 1] = 1;
            num -= 1;
        }

        // 遍历花坛中间部分，尝试种植花朵
        for (int i = 1; i < sz - 1; i++) {
            if (flowerbed[i] != 1 && flowerbed[i + 1] != 1 && flowerbed[i - 1] != 1) {
                flowerbed[i] = 1;
                num -= 1;
            }
        }

        // 检查是否成功种植了所有需要的花朵
        return num <= 0;
    }
};
