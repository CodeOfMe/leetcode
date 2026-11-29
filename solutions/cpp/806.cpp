// 806. Number of Lines To Write String
#include "common.h"
class Solution {
public:
    // 逐字符累计宽度，超过 100 另起一行。返回 {行数, 当前行已用宽度}。
    vector<int> numberOfLines(vector<int>& widths, string s) {
        int left = 0, lines = 1;
        for (char c : s) {
            int w = widths[c - 'a'];
            if (left + w <= 100) {
                left += w;
            } else {
                lines += 1;
                left = w;
            }
        }
        return {lines, left};
    }
};
