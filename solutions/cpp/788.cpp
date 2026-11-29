// 788. Rotated Digits
#include "common.h"
class Solution {
public:
    // 统计 [1,N] 中旋转 180 度后变成不同有效数字的个数
    int rotatedDigits(int N) {
        int res = 0;
        for (int i = 1; i <= N; i++) {
            string i_str = to_string(i);
            string tmp;
            bool check_flag = true;
            // 逐字符检查并旋转：3/4/7 不可旋转；0/1/8 不变；2<->5, 6<->9
            for (char c : i_str) {
                if (c == '3' || c == '4' || c == '7') { check_flag = false; break; }
                else if (c == '0' || c == '1' || c == '8') tmp += c;
                else if (c == '2') tmp += '5';
                else if (c == '5') tmp += '2';
                else if (c == '6') tmp += '9';
                else if (c == '9') tmp += '6';
            }
            // 全部可旋转且旋转后与原数字不同才计数
            if (check_flag && i_str != tmp) res++;
        }
        return res;
    }
};
