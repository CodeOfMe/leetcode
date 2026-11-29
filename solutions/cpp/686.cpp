// 686. Repeated String Match
#include "common.h"
class Solution {
public:
    int repeatedStringMatch(string A, string B) {
        int la = A.size(), lb = B.size();
        // 从 1 到 lb/la+2，检查 B 是否是 A 重复 i 次的子串
        int maxCnt = 2 + lb / la;
        for (int i = 1; i <= maxCnt; i++) {
            string cur;
            for (int k = 0; k < i; k++) cur += A;
            if (cur.find(B) != string::npos) return i;
        }
        return -1;
    }
};
