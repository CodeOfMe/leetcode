// 392. Is Subsequence
import java.util.*;
class Solution {
    public boolean isSubsequence(String s, String t) {
        int index = -1; // 记录当前字符在 t 中的索引位置
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            // 在 t 中从 index+1 的位置开始寻找 c，若找到则更新 index
            int found = t.indexOf(c, index + 1);
            if (found == -1) return false; // 若未找到，则返回 false
            index = found;
        }
        // 如果 s 的所有字符都在 t 中按顺序出现过，则返回 true
        return true;
    }
}
