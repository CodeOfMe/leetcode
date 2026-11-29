// 49. Group Anagrams
import java.util.*;
class Solution {
    public List<List<String>> groupAnagrams(String[] strs) {
        // 用排序后的字符串作为分组键，与原 Python 的 ''.join(sorted(s)) 一致
        Map<String, List<String>> dic = new HashMap<>();
        for (String s : strs) {
            char[] arr = s.toCharArray();
            Arrays.sort(arr);
            String key = new String(arr);
            dic.computeIfAbsent(key, k -> new ArrayList<>()).add(s);
        }
        return new ArrayList<>(dic.values());
    }
}
