// 13. Roman to Integer
#include "common.h"
class Solution {
public:
    // 反向遍历：当前值小于后一位则减，否则加（初始后一位视为 'I'）
    int romanToInt(string s) {
        unordered_map<char, int> table = {{'M', 1000}, {'D', 500}, {'C', 100},
                                          {'L', 50}, {'X', 10}, {'V', 5}, {'I', 1}};
        int sm = 0, pre = table['I'];
        for (int i = (int)s.size() - 1; i >= 0; i--) {
            int v = table[s[i]];
            if (v < pre) sm -= v; else sm += v;
            pre = v;
        }
        return sm;
    }
};
