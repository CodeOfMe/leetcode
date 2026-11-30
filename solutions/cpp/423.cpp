// 423. 从英文中重建数字
#include "common.h"
class Solution {
public:
    string originalDigits(string s) {
        // 统计每个字母的出现次数
        vector<int> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        auto C = [&](char ch) { return cnt[ch - 'a']; };
        string res;
        res += string(C('z'), '0');                                  // 0
        res += string(C('o') - C('z') - C('w') - C('u'), '1');       // 1
        res += string(C('w'), '2');                                  // 2
        res += string(C('h') - C('g'), '3');                         // 3
        res += string(C('u'), '4');                                  // 4
        res += string(C('f') - C('u'), '5');                         // 5
        res += string(C('x'), '6');                                  // 6
        res += string(C('s') - C('x'), '7');                         // 7
        res += string(C('g'), '8');                                  // 8
        res += string(C('i') - C('x') - C('g') - C('f') + C('u'), '9'); // 9
        return res;
    }
};
