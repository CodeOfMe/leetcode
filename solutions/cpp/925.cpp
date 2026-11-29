// 925. Long Pressed Name
#include "common.h"
class Solution {
public:
    // 判断 typed 是否为 name 的长按变形
    bool isLongPressedName(string name, string typed) {
        int pre = -1;        // 前一个字符
        int i = 0;           // name 索引
        for (char c : typed) {
            if (i < (int)name.size() && c == name[i]) {
                pre = name[i]; i++;  // 与 name 当前字符匹配，前进
            } else if (c != pre) {
                return false;        // 与长按的前一字符也不同
            }
        }
        return i == (int)name.size(); // name 是否已全部匹配
    }
};
