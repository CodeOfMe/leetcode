// 290. Word Pattern
import java.util.*;
class Solution {
    public boolean wordPattern(String pattern, String s) {
        // 按空格切分出单词
        String[] words = s.trim().isEmpty() ? new String[0] : s.trim().split("\\s+");

        // 单词数与模式长度必须相等
        if (words.length != pattern.length()) return false;

        // 维护 word -> pattern 字符 的双射映射
        Map<String, Character> dic = new HashMap<>();
        for (int i = 0; i < words.length; i++) {
            char p0 = pattern.charAt(i);
            boolean valUsed = dic.containsValue(p0);
            if (!valUsed && !dic.containsKey(words[i])) {
                dic.put(words[i], p0);
            } else {
                if (!dic.containsKey(words[i]) || dic.get(words[i]) != p0)
                    return false;
            }
        }
        return true;
    }
}
