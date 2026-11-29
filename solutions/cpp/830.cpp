// 830. Positions of Large Groups
#include "common.h"
class Solution {
public:
    vector<vector<int>> largeGroupPositions(string S) {
        vector<vector<int>> res;
        int l = 0, r = 0;
        for (int i = 1; i < (int)S.size(); i++) {
            if (S[i] == S[i - 1]) r += 1;
            else if (r - l >= 2) res.push_back({l, r});  // 此处 S[i]!=S[i-1] 必然成立
            if (S[i] != S[i - 1]) l = r = i;              // 重置左右指针
        }
        return res;
    }
};
