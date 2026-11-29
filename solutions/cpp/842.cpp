// 842. Split Array into Fibonacci Sequence
#include "common.h"
class Solution {
public:
    string S;
    long long mx;
    int n;
    vector<int> result;
    bool found;

    // getStarter: 枚举前两个数 s1=S[:i], s2=S[i:j]
    vector<array<long long, 3>> getStarter() {
        vector<array<long long, 3>> arr;
        for (int i = 1; i <= n - 2; i++) {
            for (int j = i + 1; j <= n - 1; j++) {
                string s1 = S.substr(0, i), s2 = S.substr(i, j - i);
                if ((s1[0] == '0' && (int)s1.size() > 1) || (s2[0] == '0' && (int)s2.size() > 1)) continue;
                arr.push_back({stoll(s1), stoll(s2), (long long)j});
            }
        }
        return arr;
    }

    // dfs: arr 已确定，i 为下一待匹配位置
    bool dfs(vector<long long>& arr, int i) {
        if (i == n) {  // 整个串被完整匹配
            for (long long x : arr) result.push_back((int)x);
            return true;
        }
        long long sm = arr[arr.size() - 2] + arr[arr.size() - 1];
        int l = (int)to_string(sm).size();
        if (i + l > n) return false;
        long long nw = stoll(S.substr(i, l));
        // 新数须等于前两数之和、且不超过 mx
        if (nw == sm && 0 <= sm && sm < mx) {
            arr.push_back(nw);
            if (dfs(arr, i + l)) return true;
            arr.pop_back();
        }
        return false;
    }

    vector<int> splitIntoFibonacci(string S_) {
        S = S_;
        n = (int)S.size();
        mx = (long long)INT_MAX;  // 2**31 - 1
        auto q = getStarter();
        for (auto& p : q) {
            result.clear();
            vector<long long> arr = {p[0], p[1]};
            if (dfs(arr, (int)p[2])) return result;
        }
        return {};
    }
};
