// 420. 强密码检验器
#include "common.h"
class Solution {
public:
    int strongPasswordChecker(string s) {
        int n = (int)s.size();
        // 计算缺失的类型数量
        int missing_type = 3;
        bool has_lower = false, has_upper = false, has_digit = false;
        for (char c : s) {
            if (c >= 'a' && c <= 'z') has_lower = true;   // 小写字母
            if (c >= 'A' && c <= 'Z') has_upper = true;   // 大写字母
            if (c >= '0' && c <= '9') has_digit = true;   // 数字
        }
        if (has_lower) missing_type -= 1;
        if (has_upper) missing_type -= 1;
        if (has_digit) missing_type -= 1;

        int change = 0;  // 需要改变的操作数
        int one = 0, two = 0;  // len%3==0, len%3==1 的重复序列数量
        int p = 2;
        while (p < n) {
            if (s[p] == s[p - 1] && s[p] == s[p - 2]) {  // 三个连续相同字符
                int length = 2;
                while (p < n && s[p] == s[p - 1]) {
                    length += 1;
                    p += 1;
                }
                change += length / 3;
                if (length % 3 == 0) one += 1;
                else if (length % 3 == 1) two += 1;
            } else {
                p += 1;
            }
        }

        if (n < 6) {
            return max(missing_type, 6 - n);  // 字符串太短
        } else if (n <= 20) {
            return max(missing_type, change);  // 长度合理
        } else {
            int del = n - 20;  // 计算删除的字符数量
            change -= min(del, one);
            change -= min(max(del - one, 0), two * 2) / 2;
            change -= max(del - one - 2 * two, 0) / 3;
            return del + max(missing_type, change);
        }
    }
};
