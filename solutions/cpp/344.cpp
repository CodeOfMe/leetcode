// 344. Reverse String
#include "common.h"

class Solution {
public:
    // 原地反转字符数组
    void reverseString(vector<char>& s) {
        // 遍历前半部分，交换 i 与对称位置末尾元素
        for (int i = 0; i < (int)s.size() / 2; i++) {
            std::swap(s[i], s[s.size() - i - 1]);
        }
    }
};
