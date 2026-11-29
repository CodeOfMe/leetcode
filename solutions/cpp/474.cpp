// 474. Ones And Zeroes
#include "common.h"
class Solution {
    vector<int> st, c0, c1; // 去重字符串的剩余计数与 0/1 个数
    int m, n, total, res;
    unordered_set<long long> memo; // (zeros,ones,cnt) 记忆键

    long long key(int z, int o, int c) {
        return ((long long)z * (n + 1) + o) * (total + 1) + c;
    }

    // DFS：zeros/ones 剩余配额，cnt 已选数量
    void dfs(int zeros, int ones, int cnt) {
        long long k = key(zeros, ones, cnt);
        if (!memo.count(k)) {
            if (cnt > res) res = cnt;
            if (zeros || ones) {
                for (int i = 0; i < (int)st.size(); i++) {
                    if (st[i] && c0[i] <= zeros && c1[i] <= ones) {
                        st[i] -= 1;
                        dfs(zeros - c0[i], ones - c1[i], cnt + 1);
                        st[i] += 1;
                    }
                }
            }
            memo.insert(k);
        }
    }

public:
    int findMaxForm(vector<string>& strs, int m_, int n_) {
        m = m_; n = n_; total = (int)strs.size(); res = 0;
        // 去重并统计每个串 0/1 个数（Counter(strs)）
        unordered_map<string, int> idx;
        for (const string& s : strs) {
            auto it = idx.find(s);
            if (it == idx.end()) {
                int z = 0, o = 0;
                for (char ch : s) { if (ch == '0') z++; else if (ch == '1') o++; }
                idx[s] = (int)st.size();
                st.push_back(0); c0.push_back(z); c1.push_back(o);
            }
            st[idx[s]] += 1;
        }
        dfs(m, n, 0);
        return res;
    }
};
