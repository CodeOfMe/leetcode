// 1253. Reconstruct a 2-Row Binary Matrix
#include "common.h"
class Solution {
public:
    // 贪心：列和 2 两行都填 1；列和 1 优先填剩余容量较大的一行；容量不足或最终未归零返回空
    vector<vector<int>> reconstructMatrix(int upper, int lower, vector<int>& colsum) {
        int n = colsum.size();
        vector<vector<int>> res(2, vector<int>(n, 0));
        for (int j = 0; j < n; j++) {
            int sm = colsum[j];
            if (sm == 2) {
                if (upper == 0 || lower == 0) return {};
                upper--; lower--;
                res[0][j] = res[1][j] = 1;
            } else if (sm) {
                if (upper == 0 && lower == 0) return {};
                if (upper >= lower) { upper--; res[0][j] = 1; }
                else { lower--; res[1][j] = 1; }
            }
        }
        if (upper != 0 || lower != 0) return {};
        return res;
    }
};
