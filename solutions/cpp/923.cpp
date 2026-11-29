// 923. 3Sum With Multiplicity
#include "common.h"
class Solution {
public:
    static const long long MOD = 1000000007LL;

    int threeSumMulti(vector<int>& A, int target) {
        unordered_map<int, long long> c;   // 计数器
        vector<int> keys;                  // 保持首次出现顺序，等价 Counter 的 keys
        for (int x : A) { if (!c[x]) keys.push_back(x); c[x]++; }
        long long res = 0;
        // combinations_with_replacement(c, 2)：枚举两个值（可相同）
        for (int a = 0; a < (int)keys.size(); a++)
            for (int b = a; b < (int)keys.size(); b++) {
                int i = keys[a], j = keys[b];
                int k = target - i - j;
                if (i == j && j == k) {
                    long long n = c[i];
                    res += n * (n - 1) * (n - 2) / 6;          // C(n,3)
                } else if (i == j && j != k) {
                    long long n = c[i];
                    res += n * (n - 1) / 2 * c[k];             // C(n,2)*c[k]
                } else if (k > i && k > j) {
                    res += c[i] * c[j] * c[k];                 // 三个不同
                }
            }
        return (int)(res % MOD);
    }
};
