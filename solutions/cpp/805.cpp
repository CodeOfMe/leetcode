// 805. Split Array With Same Average
#include "common.h"
class Solution {
public:
    // 记忆化搜索 find(target,k,i)：能否从 A[i:] 选 k 个数凑出 target。
    // not_found 记录某 (target,k) 失败时的最小起点 i，用于剪枝。
    // 只在 s*i % n == 0 时调用，target 实际为整数，用 int 表达。
    vector<int> A;
    int n;
    map<pair<int,int>, int> not_found;

    bool find(int target, int k, int i) {
        auto key = make_pair(target, k);
        auto it = not_found.find(key);
        if (it != not_found.end() && it->second <= i) return false;
        if (k == 0) return target == 0;
        if (k + i > n) return false;
        bool res = find(target - A[i], k - 1, i + 1) || find(target, k, i + 1);
        if (!res) {
            auto jt = not_found.find(key);
            int cur = (jt != not_found.end()) ? jt->second : n;
            not_found[key] = min(cur, i);
        }
        return res;
    }

    bool splitArraySameAverage(vector<int>& _A) {
        A = _A;
        n = A.size();
        not_found.clear();
        int s = 0;
        for (int x : A) s += x;
        for (int i = 1; i <= n / 2; i++) {
            if ((s * i) % n == 0) {
                if (find((s * i) / n, i, 0)) return true;
            }
        }
        return false;
    }
};
