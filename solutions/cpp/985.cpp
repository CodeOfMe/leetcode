// 985. Sum of Even Numbers After Queries
#include "common.h"
class Solution {
public:
    vector<int> sumEvenAfterQueries(vector<int>& A, vector<vector<int>>& queries) {
        int even_sum = 0;
        for (int a : A) if (a % 2 == 0) even_sum += a;
        vector<int> res;
        for (auto& q : queries) {
            int val = q[0], ind = q[1];
            if (A[ind] % 2 == 0) even_sum -= A[ind];
            A[ind] += val;
            if (A[ind] % 2 == 0) even_sum += A[ind];
            res.push_back(even_sum);
        }
        return res;
    }
};
