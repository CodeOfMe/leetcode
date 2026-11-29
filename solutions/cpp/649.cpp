// 649. Dota2 Senate
#include "common.h"

class Solution {
public:
    // 逐轮模拟：banR/banD 记录 R/D 阵营需禁掉对方的剩余次数
    string predictPartyVictory(string senate) {
        int banR = 0, banD = 0;
        string cur = senate, nxt;
        while (true) {
            int rCnt = 0, dCnt = 0;
            nxt.clear();
            for (char s : cur) {
                if (s == 'R') {
                    rCnt += 1;
                    if (banR > 0) banR -= 1;
                    else { banD += 1; dCnt -= 1; nxt += s; }
                } else if (s == 'D') {
                    dCnt += 1;
                    if (banD > 0) banD -= 1;
                    else { banR += 1; rCnt -= 1; nxt += s; }
                }
            }
            if (dCnt < 0 && 0 < rCnt) return "Radiant";
            if (rCnt < 0 && 0 < dCnt) return "Dire";
            cur = nxt;
        }
    }
};
