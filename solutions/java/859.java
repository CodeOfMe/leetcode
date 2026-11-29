// 859. Buddy Strings
import java.util.*;
class Solution {
    // 判断能否交换 s 中的两个字符使 s 与 goal 相同
    public boolean buddyStrings(String s, String goal) {
        if (s.length() != goal.length()) return false; // 长度不等
        boolean[] seen = new boolean[256];
        boolean hasDuplicate = false; // s 中是否有重复字符
        int[] diffA = new int[2], diffB = new int[2];
        int dc = 0;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (seen[c]) hasDuplicate = true;
            seen[c] = true;
            if (s.charAt(i) != goal.charAt(i)) {
                if (dc < 2) { diffA[dc] = s.charAt(i); diffB[dc] = goal.charAt(i); }
                dc++;
            }
        }
        // 恰两处不同且可互换，或完全相同且有重复字符
        if (dc == 2) return diffA[0] == diffB[1] && diffA[1] == diffB[0];
        if (dc == 0) return hasDuplicate;
        return false;
    }
}
