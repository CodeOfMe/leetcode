// 992. Subarrays with K Different Integers
#include "common.h"
class Solution {
public:
    // 统计最多 K 种不同整数的子数组数
    int atMostK(vector<int>& A, int K) {
        unordered_map<int, int> count;
        int res = 0, i = 0;
        for (int j = 0; j < (int)A.size(); j++) {
            if (count[A[j]] == 0) K--;
            count[A[j]]++;
            while (K < 0) {
                count[A[i]]--;
                if (count[A[i]] == 0) K++;
                i++;
            }
            res += j - i + 1;
        }
        return res;
    }
    int subarraysWithKDistinct(vector<int>& A, int K) {
        // 恰好 K 种 = 最多 K 种 - 最多 K-1 种
        return atMostK(A, K) - atMostK(A, K - 1);
    }
};
