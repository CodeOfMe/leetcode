// 1081. Smallest Subsequence of Distinct Characters
#include "common.h"
class Solution {
public:
    // 寻找字符串 S 的最短子序列，使其包含 S 中每个不同字符恰好一次（字典序最小）。
    string smallestSubsequence(string S) {
        // last[c] 记录每个字符最后出现的位置
        unordered_map<char, int> last;
        for (int i = 0; i < (int)S.size(); i++) last[S[i]] = i;

        string res; // 结果字符串
        int left = 0; // 左指针

        while (!last.empty()) { // 当 last 不为空时继续循环
            // 找到 last 中最小的索引值
            int right = INT_MAX;
            for (auto& kv : last) right = min(right, kv.second);

            // 在左区间 [left, right] 内寻找最左侧且不在结果字符串中的最小字符及其索引
            char bestC = 0; int bestI = -1;
            for (int i = left; i <= right; i++) {
                if (res.find(S[i]) != string::npos) continue; // 已在结果中
                if (bestI == -1 || make_pair(S[i], i) < make_pair(S[bestI], bestI)) {
                    bestC = S[i]; bestI = i;
                }
            }

            left = bestI + 1;   // 更新左指针为当前字符的下一个位置
            res += bestC;       // 将找到的字符添加到结果
            last.erase(bestC);  // 从 last 中删除该字符以防止重复使用
        }
        return res;
    }
};
