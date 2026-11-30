// 820. Short Encoding of Words
import java.util.*;
class Solution {
    // 用集合去重，再删除每个单词的所有非空真后缀，最后求剩余单词长度+1 之和。
    public int minimumLengthEncoding(String[] words) {
        Set<String> s = new HashSet<>(Arrays.asList(words));
        for (String word : words) {
            for (int i = 1; i < word.length(); i++) {
                s.remove(word.substring(i));
            }
        }
        int res = 0;
        for (String w : s) res += w.length() + 1;
        return res;
    }
}
