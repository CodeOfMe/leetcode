// 777. Swap Adjacent in LR String
#include "common.h"
class Solution {
public:
    // 用字典记录 L/R 在 start 与 end 中的位置，比较字符序列与位置关系。
    // L 只能左移，R 只能右移。
    bool canTransform(string start, string end) {
        string newS, newE;
        for (char c : start) if (c != 'X') newS += c;
        for (char c : end) if (c != 'X') newE += c;
        vector<int> sL, sR, eL, eR;
        for (int i = 0; i < (int)start.size(); i++) {
            if (start[i] == 'L') sL.push_back(i);
            else if (start[i] == 'R') sR.push_back(i);
        }
        for (int i = 0; i < (int)end.size(); i++) {
            if (end[i] == 'L') eL.push_back(i);
            else if (end[i] == 'R') eR.push_back(i);
        }
        if (newS == newE && sL.size() == eL.size() && sR.size() == eR.size()) {
            bool ok = true;
            for (int i = 0; i < (int)sR.size(); i++) if (sR[i] > eR[i]) { ok = false; break; }
            for (int i = 0; ok && i < (int)sL.size(); i++) if (sL[i] < eL[i]) { ok = false; break; }
            if (ok) return true;
        }
        return false;
    }
};
