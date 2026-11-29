// 1138. Alphabet Board Path
#include "common.h"
class Solution {
public:
    string alphabetBoardPath(string target) {
        int x = 0, y = 0; // 当前位置坐标
        string res;
        for (char c : target) {
            int idx = c - 'a';
            int xx = idx / 5, yy = idx % 5; // 目标坐标
            // 先左/上再下/右，避免 'z' 处越界
            if (yy < y) res += string(y - yy, 'L'); // 左移
            if (xx > x) res += string(xx - x, 'D'); // 下移
            if (xx < x) res += string(x - xx, 'U'); // 上移
            if (yy > y) res += string(yy - y, 'R'); // 右移
            res += '!'; // 到达目标
            x = xx; y = yy;
        }
        return res;
    }
};
