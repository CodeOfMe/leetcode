// 813. Largest Sum of Averages
#include "common.h"
class Solution {
public:
    double largestSumOfAverages(vector<int>& A, int K) {
        int n = (int)A.size();
        // memo[i][k]: 前 i 个数分成 k 组的最大平均分之和
        vector<vector<double>> memo(n + 1, vector<double>(K + 1, -1.0));
        function<double(int,int)> search = [&](int i, int k) -> double {
            if (i < k) return 0.0;
            if (memo[i][k] >= 0.0) return memo[i][k];
            if (k == 1) {
                double s = 0.0;
                for (int j = 0; j < i; j++) s += A[j];
                return memo[i][k] = s / i;
            }
            double cur = 0.0, best = 0.0;
            for (int p = i - 1; p >= 1; p--) {
                cur += A[p];
                best = max(best, search(p, k - 1) + cur / (i - p));
            }
            return memo[i][k] = best;
        };
        return search(n, K);
    }
};
