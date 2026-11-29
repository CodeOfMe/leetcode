// 383. Ransom Note
#include "common.h"
class Solution {
public:
    // 统计 magazine 中每个字符的次数，逐个消耗 ransomNote 所需字符
    bool canConstruct(string ransomNote, string magazine) {
        vector<int> cnt(256, 0);
        for (char c : magazine) cnt[(unsigned char)c]++;
        for (char c : ransomNote) {
            if (cnt[(unsigned char)c] > 0) cnt[(unsigned char)c]--;
            else return false;
        }
        return true;
    }
};
