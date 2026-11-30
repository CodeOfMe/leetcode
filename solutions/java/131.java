// 131. Palindrome Partitioning
import java.util.*;

class Solution {
    // 判断字符串是否回文
    boolean isPal(String s) {
        int l = 0, r = s.length() - 1;
        while (l < r) { if (s.charAt(l) != s.charAt(r)) return false; l++; r--; }
        return true;
    }

    // 忠实移植 Python 的增量构造：q 初始 [[s[0]]]，逐字符扩展
    public List<List<String>> partition(String s) {
        int n = s.length();
        List<List<String>> q = new ArrayList<>();
        q.add(new ArrayList<>(Arrays.asList(String.valueOf(s.charAt(0)))));

        for (int i = 1; i < n; i++) {
            List<List<String>> newq = new ArrayList<>();
            for (List<String> arr : q) {
                String last = arr.get(arr.size() - 1);
                String cur = last + s.charAt(i);
                // 未到末尾，或 cur 本身回文，则把最后一段合并进 cur
                if (i < n - 1 || isPal(cur)) {
                    List<String> t = new ArrayList<>(arr.subList(0, arr.size() - 1));
                    t.add(cur);
                    newq.add(t);
                }
                // 最后一段本身回文，则单独成一项
                if (isPal(last)) {
                    List<String> t = new ArrayList<>(arr);
                    t.add(String.valueOf(s.charAt(i)));
                    newq.add(t);
                }
            }
            q = newq;
        }
        return q;
    }
}
