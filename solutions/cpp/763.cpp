// 763. Partition Labels
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 思路：每次找最小的 i，使前缀 S[:i] 的字符集与剩余 S[i:] 的字符集无交集。
    vector<int> partitionLabels(string S) {
        vector<int> sizes;
        int n = S.size(), start = 0;
        while (start < n) {
            int i = 1;
            while (true) {
                bool seen[26] = {false};
                bool overlap = false;
                for (int k = start; k < start + i; k++) seen[S[k] - 'a'] = true;
                for (int k = start + i; k < n; k++) {
                    if (seen[S[k] - 'a']) { overlap = true; break; }
                }
                if (!overlap) break;
                i++;
            }
            sizes.push_back(i);
            start += i;
        }
        return sizes;
    }
};
