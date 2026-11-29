// 728. Self Dividing Numbers
#include "common.h"
class Solution {
public:
    // 自除数：能被自身每一位数字整除（且不含 0）
    vector<int> selfDividingNumbers(int left, int right) {
        vector<int> res;
        for (int num = left; num <= right; num++) {
            int x = num;
            bool ok = true;
            while (x > 0) {
                int d = x % 10;
                if (d == 0 || num % d != 0) {  // 含 0 或不能整除则不是自除数
                    ok = false;
                    break;
                }
                x /= 10;
            }
            if (ok) res.push_back(num);
        }
        return res;
    }
};
