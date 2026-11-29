// 765. Couples Holding Hands
#include "common.h"
class Solution {
public:
    // 贪心：遍历每对座位 (i, i+1)。若 i 处的人与其伴侣不在 i+1，
    // 就把伴侣换到 i+1，并把原来 i+1 处的人放到伴侣旧位置，交换计数加一。
    int minSwapsCouples(vector<int>& row) {
        int n = row.size();
        vector<int> index(n);
        for (int i = 0; i < n; i++) index[row[i]] = i;

        int res = 0;
        for (int i = 0; i + 1 < n; i += 2) {
            int partner = (row[i] % 2 == 0) ? row[i] + 1 : row[i] - 1;
            if (row[i + 1] != partner) {
                int f = row[i + 1];
                int pos = index[partner];
                row[i + 1] = partner;
                row[pos] = f;
                index[partner] = i + 1;
                index[f] = pos;
                res += 1;
            }
        }
        return res;
    }
};
