// 932. Beautiful Array
#include "common.h"
class Solution {
public:
    // 递归构造：前半部分由 N-N//2 的美丽数组映射而来，偶数在前奇数在后
    vector<int> beautifulArray(int N) {
        if (N == 1) return {1};
        vector<int> half = beautifulArray(N - N / 2);
        vector<int> res;
        for (int i : half) { int v = i * 2; if (v <= N) res.push_back(v); }  // 偶数
        for (int i : half) res.push_back(i * 2 - 1);                         // 奇数
        return res;
    }
};
