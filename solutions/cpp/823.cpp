// 823. Binary Trees With Factors
#include "common.h"
class Solution {
public:
    // 排序后 DP：trees[x] = 1 + sum(trees[f] * trees[x/f])，对每个能整除且商也在集合中的因子 f。
    // 结果对 1e9+7 取模。
    int numFactoredBinaryTrees(vector<int>& A) {
        sort(A.begin(), A.end());
        const long long MOD = 1000000007LL;
        unordered_map<long long, long long> trees;
        long long res = 0;
        for (int i = 0; i < (int)A.size(); i++) {
            long long num = A[i];
            long long cnt = 1; // 基础情况：单节点
            for (int j = 0; j < i; j++) {
                long long f = A[j];
                if (num % f == 0 && trees.count(num / f)) {
                    cnt = (cnt + trees[f] * trees[num / f]) % MOD;
                }
            }
            trees[num] = cnt;
            res = (res + cnt) % MOD;
        }
        return (int)res;
    }
};
