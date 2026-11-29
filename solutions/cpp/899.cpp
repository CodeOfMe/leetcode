// 899. Orderly Queue
#include "common.h"
class Solution {
public:
    string orderlyQueue(string S, int K) {
        if (K > 1) {                                      // K>1 可任意重排，排序即可
            sort(S.begin(), S.end());
            return S;
        }
        string res = S;                                   // K==1：取所有旋转串最小值
        for (int i = 1; i < (int)S.size(); i++) {
            string rot = S.substr(i) + S.substr(0, i);    // S[i:] + S[:i]
            if (rot < res) res = rot;
        }
        return res;
    }
};
