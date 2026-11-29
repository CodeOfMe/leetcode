// 557. Reverse Words in a String III
#include "common.h"
class Solution {
public:
    // 按空格分词，逐词反转，空格位置保持不变
    string reverseWords(string s) {
        int n = s.size();
        string out;
        int j = 0;  // 当前单词起始位置
        for (int i = 0; i < n; i++) {
            if (i == n - 1) {
                // 最后一个字符：处理剩余部分并反转
                out.append(s.rbegin() + (n - 1 - i), s.rbegin() + (n - j));
                return out;
            }
            if (s[i] == ' ') {
                // 遇到空格：反转当前单词，保留空格
                for (int k = i - 1; k >= j; k--) out += s[k];
                out += ' ';
                j = i + 1;
            }
        }
        return out;
    }
};
