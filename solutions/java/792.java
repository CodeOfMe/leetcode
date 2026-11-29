// 792. Number of Matching Subsequences
import java.util.*;
class Solution {
    // 检查 word 是否是 s 的子序列：在 s 中从前往后依次查找每个字符
    private boolean checkSubsequence(String s, String word) {
        int index = 0;
        for (char ch : word.toCharArray()) {
            index = s.indexOf(ch, index) + 1;   // 从当前 index 起查找该字符
            if (index == 0) return false;       // indexOf 返回 -1 表示找不到
        }
        return true;
    }

    // 统计 words 中有多少字符串是 S 的子序列
    public int numMatchingSubseq(String S, String[] words) {
        int total = 0;
        for (String w : words) if (checkSubsequence(S, w)) total++;
        return total;
    }
}
