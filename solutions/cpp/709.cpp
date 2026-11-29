// 709. To Lower Case
#include "common.h"
class Solution {
public:
    // 把大写字母转成小写，其它字符不变
    string toLowerCase(string s) {
        for (char& c : s) {
            if (c >= 65 && c <= 90) c = c + 32;
        }
        return s;
    }
};
