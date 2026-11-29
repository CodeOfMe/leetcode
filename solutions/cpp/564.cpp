// 564. Find the Closest Palindrome
#include "common.h"
class Solution {
    // 构造 start + reverse(start[:-1] 或 start) 形式的回文候选
    string buildPal(long long start, int K) {
        string startStr = to_string(start);
        string out = startStr;
        // 奇数长度去掉末位再镜像，偶数长度直接镜像整个前缀
        int mirrorFrom = (K % 2) ? (int)startStr.size() - 1 : (int)startStr.size();
        for (int i = mirrorFrom - 1; i >= 0; i--) out += startStr[i];
        return out;
    }
public:
    // 生成候选回文数：长度相同（由前缀 +/-1 构造）与长度 +/-1（10^k +/-1），
    // 取与原数差最小者；差相同取更小的候选
    string nearestPalindromic(string S) {
        int K = S.size();
        long long orig = stoll(S);
        vector<string> candidates;
        // 基本候选：10^(K-1) 与 10^K 各 +/-1
        for (int k : {K - 1, K}) {
            long long p = 1;
            for (int i = 0; i < k; i++) p *= 10;
            candidates.push_back(to_string(p - 1));
            candidates.push_back(to_string(p + 1));
        }
        // 前缀候选：前 (K+1)/2 位构成的整数 P，取 P-1, P, P+1 构造回文
        string prefix = S.substr(0, (K + 1) / 2);
        long long P = stoll(prefix);
        for (long long start : {P - 1, P, P + 1}) candidates.push_back(buildPal(start, K));

        string ans;
        long long ansVal = 0, ansDelta = 0;
        for (string& cand : candidates) {
            if (cand == S) continue;                 // 排除与原数相同
            if (cand.size() >= 2 && cand.substr(0, 2) == "00") continue; // 排除非法前导零
            long long val = stoll(cand);
            long long delta = llabs(orig - val);
            if (ans.empty() || delta < ansDelta || (delta == ansDelta && val < ansVal)) {
                ans = cand;
                ansVal = val;
                ansDelta = delta;
            }
        }
        return ans;
    }
};
