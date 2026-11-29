// 500. Keyboard Row
import java.util.*;
class Solution {
    public String[] findWords(String[] words) {
        // 三行字符串集合，判定单词小写后是否全落同一行。
        String[] rows = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
        List<String> res = new ArrayList<>();
        for (String w : words) {
            String low = w.toLowerCase();
            for (String row : rows) {
                boolean ok = true;
                for (char c : low.toCharArray()) {
                    if (row.indexOf(c) < 0) { ok = false; break; }
                }
                if (ok) { res.add(w); break; }
            }
        }
        return res.toArray(new String[0]);
    }
}
