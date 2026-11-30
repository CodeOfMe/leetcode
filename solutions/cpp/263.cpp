// 263. Ugly Number
#include "common.h"
class Solution {
public:
    // 判断一个数是否只有质因数 2、3、5
    bool isUgly(int num) {
        if (num <= 0) return false;  // 非正数不是丑数
        while (num > 1) {
            // 既不能被 2、3、5 整除，则不是丑数
            if (num % 2 != 0 && num % 3 != 0 && num % 5 != 0)
                return false;
            // 去除一个最小质因数（2、3 或 5）
            if (num % 2 == 0) num /= 2;
            else if (num % 3 == 0) num /= 3;
            else num /= 5;
        }
        return num == 1;
    }
};
