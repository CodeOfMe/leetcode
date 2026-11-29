// 1247. Minimum Swaps to Make Strings Equal
#include "common.h"
class Solution {
public:
    // 统计错位对 xy 与 yx；同向两两配对各 1 次，剩余异向一对需 2 次
    int minimumSwap(string s1, string s2) {
        int xy = 0, yx = 0;
        for (int i = 0; i < (int)s1.size(); i++) {
            if (s1[i] == 'x' && s2[i] == 'y') xy++;
            else if (s1[i] == 'y' && s2[i] == 'x') yx++;
        }
        if (xy % 2 != yx % 2) return -1;
        return (xy + yx) / 2 + (xy % 2) * 2;
    }
};
