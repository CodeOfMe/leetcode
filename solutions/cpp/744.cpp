// 744. Find Smallest Letter Greater Than Target
#include "common.h"
class Solution {
public:
    char nextGreatestLetter(vector<char>& letters, char target) {
        // upper_bound 找第一个严格大于 target 的字符（对应 Python 的 bisect_right），
        // 取模保证索引不越界（找不到时回绕到首字符）
        int n = letters.size();
        int idx = upper_bound(letters.begin(), letters.end(), target) - letters.begin();
        return letters[idx % n];
    }
};
