// 336. Palindrome Pairs
import java.util.*;
class Solution {
    public List<List<Integer>> palindromePairs(String[] words) {
        // 建立单词 -> 下标映射（后出现者覆盖，等价 Python 字典推导）
        Map<String, Integer> index = new HashMap<>();
        for (int i = 0; i < words.length; i++) index.put(words[i], i);

        List<List<Integer>> res = new ArrayList<>();
        for (int i = 0; i < words.length; i++) {
            String w = words[i];
            for (int j = 0; j <= w.length(); j++) {
                String pre = w.substring(0, j);
                String suf = w.substring(j);

                // 前半是回文：反转后半查表
                if (new StringBuilder(pre).reverse().toString().equals(pre)) {
                    String rsuf = new StringBuilder(suf).reverse().toString();
                    if (!rsuf.equals(w) && index.containsKey(rsuf))
                        res.add(Arrays.asList(index.get(rsuf), i));
                }

                // 后半是回文且不是整个串：反转前半查表
                if (j != w.length() && new StringBuilder(suf).reverse().toString().equals(suf)) {
                    String rpre = new StringBuilder(pre).reverse().toString();
                    if (!rpre.equals(w) && index.containsKey(rpre))
                        res.add(Arrays.asList(i, index.get(rpre)));
                }
            }
        }
        return res;
    }
}
