// 58. Length of Last Word
#include "common.h"
class Solution {
public:
    int lengthOfLastWord(string s) {
        if (s.empty()) return 0;
        int count = 0, prev_count = 0;
        for (char letter : s) {
            if (count > 0) prev_count = count;   // 记录前一个单词长度
            if (letter == ' ') { count = 0; continue; }
            count += 1;
        }
        return count > 0 ? count : prev_count;
    }
};
