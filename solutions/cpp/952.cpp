// 952. Largest Component Size by Common Factor
#include "common.h"
class Solution {
public:
    vector<int> parent;
    int find(int i) { return parent[i] == i ? i : parent[i] = find(parent[i]); }
    vector<int> primeFactors(int n) {
        vector<int> res;
        if (n % 2 == 0) { res.push_back(2); while (n % 2 == 0) n /= 2; }
        for (int i = 3; (long long)i * i <= n; i += 2)
            if (n % i == 0) { res.push_back(i); while (n % i == 0) n /= i; }
        if (n > 2) res.push_back(n);
        return res;
    }
    int largestComponentSize(vector<int>& A) {
        int n = A.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        unordered_map<int, int> dic;            // 质因数 -> 最近出现的索引
        for (int i = 0; i < n; i++) {
            for (int p : primeFactors(A[i])) {
                if (dic.count(p)) parent[find(i)] = find(dic[p]);
                dic[p] = i;
            }
        }
        unordered_map<int, int> cnt;
        int best = 0;
        for (int i = 0; i < n; i++) best = max(best, ++cnt[find(i)]);
        return best;
    }
};
