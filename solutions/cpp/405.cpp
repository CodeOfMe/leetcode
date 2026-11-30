// 405. Convert a Number to Hexadecimal
#include "common.h"

class Solution {
public:
    // 将给定的整数转换为16进制字符串
    string toHex(int num) {
        if (num == 0) return "0";
        // 用于映射16进制字符
        const string mp = "0123456789abcdef";
        string ans;
        // 处理8次循环，int 型整数最多用8个16进制位表示
        for (int i = 0; i < 8; i++) {
            int n = num & 15;        // 取最低四位进行转换
            ans = mp[n] + ans;       // 将当前字符加入结果字符串的开头
            num >>= 4;               // 向右移动4位，处理下一位
        }
        // 移除前导零
        size_t p = ans.find_first_not_of('0');
        return p == string::npos ? "0" : ans.substr(p);
    }
};
