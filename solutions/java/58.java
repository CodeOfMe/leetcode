// 58. Length of Last Word
import java.util.*;
class Solution {
    public int lengthOfLastWord(String s) {
        if (s.length() == 0) return 0;
        int count = 0, prevCount = 0;
        for (char letter : s.toCharArray()) {
            if (count > 0) prevCount = count; // 记录前一个单词长度
            if (letter == ' ') { count = 0; continue; }
            count += 1;
        }
        return count > 0 ? count : prevCount;
    }
}
