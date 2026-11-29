// 848. Shifting Letters
#include "common.h"

class Solution {
public:
    string shiftingLetters(string s, vector<int>& shifts) {
        // sm 为从当前位置开始往后的累积偏移量
        long long sm = 0;
        for (int x : shifts) sm += x % 26;
        sm %= 26;

        string res = s;
        for (int i = 0; i < (int)s.size(); i++) {
            // 与 Python 的取模语义对齐（结果非负）
            long long m = ((sm % 26) + 26) % 26;
            long long move = (long long)s[i] + m;
            if (move > 122) move -= 26;
            res[i] = (char)move;
            sm -= shifts[i];
        }
        return res;
    }
};
