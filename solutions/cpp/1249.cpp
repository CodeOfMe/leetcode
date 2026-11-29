// 1249. Minimum Remove to Make Valid Parentheses
#include "common.h"
class Solution {
public:
    // 两遍扫描：第一遍正序丢多余右括号，第二遍对反转串丢多余左括号；每遍后反转结果
    string minRemoveToMakeValid(string s) {
        char l = '(', r = ')';
        for (int pass = 0; pass < 2; pass++) {
            string res;
            int b = 0;
            for (char c : s) {
                if (c == r && b <= 0) continue;
                if (c == l) b++;
                if (c == r) b--;
                res += c;
            }
            reverse(res.begin(), res.end());
            s = res;
            swap(l, r);
        }
        return s;
    }
};
