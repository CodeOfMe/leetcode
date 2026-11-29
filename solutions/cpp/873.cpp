// 873. Length of Longest Fibonacci Subsequence
#include "common.h"
class Solution {
public:
    int lenLongestFibSubseq(vector<int>& A) {
        int n = A.size();
        unordered_map<long long, int> pair;   // (a,b) 打包成 64 位键 -> 长度
        unordered_set<int> back;              // 已遍历过的元素
        int res = 0;
        auto pack = [](int a, int b) -> long long {
            return ((long long)a << 32) | (unsigned int)b;
        };
        for (int i = 0; i < n; i++) {
            back.insert(A[i]);
            int j = i + 1;
            long long mx = 2LL * A[i];
            while (j < n && A[j] < mx) {
                long long k = pack(A[j] - A[i], A[i]);
                int v;
                auto it = pair.find(k);
                if (it != pair.end()) {
                    v = it->second + 1;       // 前一对存在，长度加 1
                } else {
                    v = back.count(A[j] - A[i]) ? 3 : 2;
                }
                pair[pack(A[i], A[j])] = v;
                res = max(res, v);
                j++;
            }
        }
        return res > 2 ? res : 0;
    }
};
