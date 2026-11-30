// 434. Number of Segments in a String
#include "common.h"

class Solution {
public:
    // 统计由空格分隔的单词个数，等价于 Python 的 len(s.split())
    int countSegments(string s) {
        int res = 0, inWord = 0;
        for (char c : s) {
            if (c == ' ') {
                inWord = 0;
            } else if (!inWord) {
                inWord = 1;
                res++;
            }
        }
        return res;
    }
};
