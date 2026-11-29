// 528. Random Pick with Weight
#include "common.h"
class Solution {
public:
    // 保存权重前缀和对应的区间，pickIndex 在 [1, sum] 内取随机数并二分定位，
    // 与 Python 的 ranges / 二分逻辑一致。
    vector<int> lo, hi;
    int mn, mx;

    Solution(vector<int>& w) {
        int sm = 0;
        for (int weight : w) {
            lo.push_back(sm);
            hi.push_back(sm + weight);
            sm += weight;
        }
        mn = 1;
        mx = sm;
    }

    int pickIndex() {
        // random.randint(mn, mx) 闭区间
        int num = rand() % (mx - mn + 1) + mn;
        int l = 0, r = (int)lo.size() - 1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (hi[mid] < num) l = mid + 1;
            else if (num <= lo[mid]) r = mid - 1;
            else return mid;
        }
        return -1;
    }
};
