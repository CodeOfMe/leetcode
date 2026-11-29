// 600. Non-negative Integers without Consecutive Ones
#include "common.h"

class Solution {
public:
    int findIntegers(int num) {
        // 将十进制转换为二进制字符串（等价于 bin(num)[2:]）
        string binstr;
        if (num == 0) {
            binstr = "0";
        } else {
            int n = num;
            while (n > 0) {
                binstr.push_back((char)('0' + (n & 1)));
                n >>= 1;
            }
            reverse(binstr.begin(), binstr.end());
        }
        int len = (int)binstr.size();
        int sub = 0;
        // 初始化两个数组用于存放以 '0' 和 '1' 开头的合法序列数量
        vector<int> zero(len, 1), one(len, 1);

        for (int i = 1; i < len; i++) {
            // 根据前一个状态更新当前位置的状态数
            int z = zero[i - 1] + one[i - 1];
            int o = zero[i - 1];
            zero[i] = z;
            one[i] = o;
        }

        for (int i = 1; i < len; i++) {
            // 如果找到连续两个 '1'，停止循环
            if (binstr[i] == '1' && binstr[i - 1] == '1') break;
            // 计算不包含连续 1 的子序列个数
            if (binstr[i] == '0' && binstr[i - 1] == '0') {
                sub += one[len - 1 - i];  // Python 中的 one[-1-i]
            }
        }

        return zero[len - 1] + one[len - 1] - sub;
    }
};
