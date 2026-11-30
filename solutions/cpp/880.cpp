// 880. Decoded String at Index
#include "common.h"
class Solution {
public:
    // 解码字符串 S 中的第 K 个字符。
    // 维护编码串前缀解码后的总长度 l，一旦 l >= K 就回溯：
    // 先弹出末尾的数字（把 l 除回去），再 K %= l 定位到当前段内的位置；
    // 若 K 归零则栈顶字母即答案，否则弹掉该字母并把 l 减 1。
    string decodeAtIndex(string S, int K) {
        long long l = 0, k = K;
        vector<char> stack;
        for (char c : S) {
            if (c >= '0' && c <= '9') l = l * (c - '0'); // 数字：扩展当前总长度
            else l += 1;                                  // 字母：长度加 1
            stack.push_back(c);
            while (l >= k) {
                // 弹出末尾的数字，把长度除回去
                while (!stack.empty() && stack.back() >= '0' && stack.back() <= '9') {
                    l /= (stack.back() - '0');
                    stack.pop_back();
                }
                k %= l;
                if (k == 0) return string(1, stack.back()); // 栈顶字母即答案
                l -= 1;
                stack.pop_back(); // 弹掉该字母
            }
        }
        return "";
    }
};
