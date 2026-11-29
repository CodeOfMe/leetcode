// 791. Custom Sort String
import java.util.*;
class Solution {
    // 按 S 给出的顺序重排 T；T 中不在 S 里的字符任意顺序附加在末尾
    public String customSortString(String S, String T) {
        Map<Character, Integer> c = new HashMap<>();   // 统计 T 中每个字符出现次数
        for (char ch : T.toCharArray()) c.merge(ch, 1, Integer::sum);
        Set<Character> t = new HashSet<>();
        for (char ch : T.toCharArray()) t.add(ch);
        Set<Character> t2 = new HashSet<>();
        for (char ch : S.toCharArray()) t2.add(ch);
        Set<Character> used = new HashSet<>();

        StringBuilder res = new StringBuilder();
        // 按 S 中字符顺序输出（去重：同一字符只输出一次）
        for (char ch : S.toCharArray())
            if (t.contains(ch) && !used.contains(ch)) {
                used.add(ch);
                for (int k = 0; k < c.get(ch); k++) res.append(ch);
            }
        // 附加 T 中未出现在 S 里的字符
        for (char ch : t)
            if (!t2.contains(ch))
                for (int k = 0; k < c.get(ch); k++) res.append(ch);
        return res.toString();
    }
}
