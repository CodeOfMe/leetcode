// 472. Concatenated Words
import java.util.*;
class Solution {
    // 递归检查 w 能否由集合 st 中的其它单词拼接而成（忠实还原 Python 的 check）
    boolean check(String w, Set<String> st) {
        if (st.contains(w)) return true;
        for (int i = 1; i < w.length(); i++) {
            if (st.contains(w.substring(0, i)) && check(w.substring(i), st)) return true;
        }
        return false;
    }

    public List<String> findAllConcatenatedWordsInADict(String[] words) {
        Set<String> wSet = new HashSet<>(Arrays.asList(words));
        List<String> res = new ArrayList<>();
        for (String w : words) {
            wSet.remove(w);          // 移除当前单词
            if (check(w, wSet)) res.add(w);
            wSet.add(w);             // 加回集合
        }
        return res;
    }
}
