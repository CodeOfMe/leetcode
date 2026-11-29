// 1010. Pairs of Songs With Total Durations Divisible by 60
#include "common.h"
class Solution {
public:
    int numPairsDivisibleBy60(vector<int>& time) {
        vector<int> mod(61, 0); // mod[60] 复用为答案（对应 Python mod[-1]）
        for (int t : time) {
            int r = t % 60;
            int need = (60 - r) % 60;
            mod[60] += mod[need];
            mod[r] += 1;
        }
        return mod[60];
    }
};
