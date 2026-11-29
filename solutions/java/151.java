// 151. Reverse Words in a String
import java.util.*;

class Solution {
    // 反转字符串中的单词
    public String reverseWords(String s) {
        // split("\\s+")按空白分割，反转后用空格连接
        String[] words = s.trim().split("\\s+");
        StringBuilder sb = new StringBuilder();
        for (int i = words.length - 1; i >= 0; i--) {
            if (sb.length() > 0) sb.append(" ");
            sb.append(words[i]);
        }
        return sb.toString();
    }
}
