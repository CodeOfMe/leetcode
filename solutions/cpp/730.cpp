// 730. Count Different Palindromic Subsequences
#include "common.h"
class Solution {
private:
    static const int mod = 1e9 + 7;
    string S;
    unordered_map<long long, int> memo;  // 记忆化缓存 (i, j) -> 答案

    int dfs(int i, int j) {
        auto key = (long long)i * 100000 + j;  // 拼 key 避免重复计算
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;

        long long cnt = 0;
        // 遍历 'a'..'d' 四个字符，找它们在当前子串中的首尾位置
        for (char x = 'a'; x <= 'd'; x++) {
            int l = -1, r = -1;
            for (int p = i; p <= j; p++) {
                if (S[p] == x) { l = p; break; }
            }
            if (l == -1) continue;  // 未出现该字符，跳过
            for (int p = j; p >= i; p--) {
                if (S[p] == x) { r = p; break; }
            }
            if (l != r) {
                // 左右边界不同：内部子序列递归 + 边界组成的 2 个
                cnt += dfs(l + 1, r - 1) + 2;
            } else {
                cnt += 1;  // 左右相同，仅单个字符
            }
        }
        memo[key] = (int)(cnt % mod);
        return memo[key];
    }

public:
    int countPalindromicSubsequences(string S) {
        this->S = S;
        memo.clear();
        if (S.empty()) return 0;
        return dfs(0, (int)S.size() - 1);
    }
};
