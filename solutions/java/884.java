// 884. Uncommon Words from Two Sentences
import java.util.*;
class Solution {
    public List<String> uncommonFromSentences(String s1, String s2) {
        // 统计每句的词频
        Map<String, Integer> c1 = new HashMap<>();
        Map<String, Integer> c2 = new HashMap<>();
        for (String w : s1.split(" ")) c1.merge(w, 1, Integer::sum);
        for (String w : s2.split(" ")) c2.merge(w, 1, Integer::sum);

        List<String> res = new ArrayList<>();
        // 只在 s1 出现一次且不在 s2
        for (Map.Entry<String, Integer> e : c1.entrySet())
            if (e.getValue() == 1 && !c2.containsKey(e.getKey())) res.add(e.getKey());
        // 只在 s2 出现一次且不在 s1
        for (Map.Entry<String, Integer> e : c2.entrySet())
            if (e.getValue() == 1 && !c1.containsKey(e.getKey())) res.add(e.getKey());
        return res;
    }
}
