// 843. Guess the Word
#include "common.h"

// Master 是 LeetCode 提供的交互接口，这里给出最小自洽定义以便单文件编译
class Master {
public:
    virtual int guess(string word) = 0;
    virtual ~Master() {}
};

class Solution {
    // 统计两个词相同位置相同字符的个数
    int match_count(const string& a, const string& b) {
        int m = 0;
        for (int i = 0; i < (int)a.size(); i++) if (a[i] == b[i]) m++;
        return m;
    }
public:
    // 每次选“与其它候选词完全不匹配次数最少”的词去猜，再按返回匹配数过滤候选词
    int findSecretWord(vector<string>& wordlist, Master& master) {
        int n = 0;
        vector<string> cand = wordlist;
        while (n < 6) {
            // 统计每个候选词与其它候选词完全不匹配的次数（对应 permutations 有序对）
            unordered_map<string, int> cnt;
            for (auto& w1 : cand)
                for (auto& w2 : cand)
                    if (&w1 != &w2 && match_count(w1, w2) == 0)
                        cnt[w1]++;
            // 选不匹配次数最少的候选词作为猜测（取第一个最小，对应 Python min）
            string guess = cand[0];
            int best = cnt.count(guess) ? cnt[guess] : 0;
            for (auto& w : cand) {
                int c = cnt.count(w) ? cnt[w] : 0;
                if (c < best) { best = c; guess = w; }
            }
            n = master.guess(guess);
            // 过滤：只保留与猜测词匹配数等于 n 的候选词
            vector<string> next;
            for (auto& w : cand) if (match_count(w, guess) == n) next.push_back(w);
            cand = next;
        }
        return n;
    }
};
