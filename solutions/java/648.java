// 648. Replace Words
import java.util.*;

class Solution {
    // 使用集合加速前缀查找，遍历每个单词寻找最短前缀替换
    public String replaceWords(List<String> dictionary, String sentence) {
        Set<String> s = new HashSet<>(dictionary);
        String[] words = sentence.split(" ");
        for (int j = 0; j < words.length; j++) {
            String w = words[j];
            // 检查每个前缀是否在词典中
            for (int i = 1; i < w.length(); i++) {
                if (s.contains(w.substring(0, i))) { words[j] = w.substring(0, i); break; }
            }
        }
        return String.join(" ", words);
    }
}
