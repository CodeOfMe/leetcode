// 948. Bag of Tokens
#include "common.h"
class Solution {
public:
    int bagOfTokensScore(vector<int>& tokens, int power) {
        sort(tokens.begin(), tokens.end());   // 升序排序
        int l = 0, r = (int)tokens.size() - 1, score = 0;
        while (l <= r) {
            if (power >= tokens[l]) {          // 用最小令牌换分数
                power -= tokens[l++];
                score++;
            } else if (score > 0 && l != r) {  // 用最大令牌换回得分
                power += tokens[r--];
                score--;
            } else {
                break;
            }
        }
        return score;
    }
};
