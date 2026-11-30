// 466. Count The Repetitions
import java.util.*;
class Solution {
    // start 记录 s2_idx 在某个 s1_round 出现时对应的 s2_round。
    // 当同一个 s2_idx 再次出现，说明找到了循环节，据此跳过完整周期。
    public int getMaxRepetitions(String s1, int n1, String s2, int n2) {
        int L1 = s1.length(), L2 = s2.length();
        // s2_idx 取值范围 [0, L2)，用数组模拟 Python 的 dict；-1 表示未记录
        int[] startS1 = new int[L2];
        int[] startS2 = new int[L2];
        Arrays.fill(startS1, -1);
        int s1Round = 0, s2Round = 0, s2Idx = 0;
        while (s1Round < n1) {
            s1Round += 1;
            for (int k = 0; k < L1; k++) {
                // 当前字符匹配则移动 s2_idx
                if (s1.charAt(k) == s2.charAt(s2Idx)) {
                    s2Idx += 1;
                    // 完整匹配一个 s2 字符串
                    if (s2Idx == L2) {
                        s2Round += 1;
                        s2Idx = 0;
                    }
                }
            }
            // 之前已遇到过相同 s2_idx，找到循环节
            if (startS1[s2Idx] != -1) {
                int prevS1Round = startS1[s2Idx], prevS2Round = startS2[s2Idx];
                int circleS1Round = s1Round - prevS1Round;
                int circleS2Round = s2Round - prevS2Round;
                // 计算完整周期数量并加上剩余部分
                long res = (long) (n1 - prevS1Round) / circleS1Round * circleS2Round;
                int leftS1Round = (n1 - prevS1Round) % circleS1Round + prevS1Round;
                for (int key = 0; key < L2; key++) {
                    if (startS1[key] == leftS1Round) {
                        res += startS2[key];
                        break;
                    }
                }
                return (int) (res / n2);
            } else {
                // 记录当前状态，供后续循环检查使用
                startS1[s2Idx] = s1Round;
                startS2[s2Idx] = s2Round;
            }
        }
        // 没有找到完整周期，直接计算结果
        return s2Round / n2;
    }
}
