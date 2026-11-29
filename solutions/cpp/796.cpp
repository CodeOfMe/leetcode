// 796. Rotate String
#include "common.h"
class Solution {
public:
    // 枚举所有旋转 A[i:]+A[:i]，看是否等于 B。
    bool rotateString(string s, string goal) {
        int n = s.size();
        if (n != (int)goal.size()) return false;
        if (n == 0) return true;
        for (int i = 0; i < n; i++) {
            if (s.substr(i) + s.substr(0, i) == goal) return true;
        }
        return false;
    }
};
