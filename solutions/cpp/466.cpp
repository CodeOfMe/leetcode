// 466. Count The Repetitions
#include "common.h"
class Solution {
public:
    // start 记录 s2_idx 在某个 s1_round 出现时对应的 s2_round。
    // 当同一个 s2_idx 再次出现，说明找到了循环节，据此跳过完整周期。
    int getMaxRepetitions(string s1, int n1, string s2, int n2) {
        int L1 = s1.size(), L2 = s2.size();
        // s2_idx 取值范围 [0, L2)，用数组模拟 Python 的 dict；-1 表示未记录
        vector<int> start_s1(L2, -1), start_s2(L2, 0);
        int s1_round = 0, s2_round = 0, s2_idx = 0;
        while (s1_round < n1) {
            s1_round += 1;
            for (char ch : s1) {
                // 当前字符匹配则移动 s2_idx
                if (ch == s2[s2_idx]) {
                    s2_idx += 1;
                    // 完整匹配一个 s2 字符串
                    if (s2_idx == L2) {
                        s2_round += 1;
                        s2_idx = 0;
                    }
                }
            }
            // 之前已遇到过相同 s2_idx，找到循环节
            if (start_s1[s2_idx] != -1) {
                int prev_s1_round = start_s1[s2_idx], prev_s2_round = start_s2[s2_idx];
                int circle_s1_round = s1_round - prev_s1_round;
                int circle_s2_round = s2_round - prev_s2_round;
                // 计算完整周期数量并加上剩余部分
                long long res = (long long)(n1 - prev_s1_round) / circle_s1_round * circle_s2_round;
                int left_s1_round = (n1 - prev_s1_round) % circle_s1_round + prev_s1_round;
                for (int key = 0; key < L2; key++) {
                    if (start_s1[key] == left_s1_round) {
                        res += start_s2[key];
                        break;
                    }
                }
                return (int)(res / n2);
            } else {
                // 记录当前状态，供后续循环检查使用
                start_s1[s2_idx] = s1_round;
                start_s2[s2_idx] = s2_round;
            }
        }
        // 没有找到完整周期，直接计算结果
        return s2_round / n2;
    }
};
