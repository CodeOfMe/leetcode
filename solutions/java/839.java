// 839. Similar String Groups
import java.util.*;
class Solution {
    public int numSimilarGroups(String[] A) {
        // 去重，得到唯一节点集合
        Set<String> strs = new HashSet<>(Arrays.asList(A));
        List<String> uniq = new ArrayList<>(strs);
        int n = uniq.size();
        int L = A[0].length();
        Map<String, List<String>> edges = new HashMap<>();
        for (String s : uniq) edges.put(s, new ArrayList<>());
        if (A.length >= 2 * L) {
            // 分支一：枚举交换两个字符的变体
            for (String s : uniq) {
                for (int i = 0; i < L - 1; i++)
                    for (int j = i + 1; j < L; j++) {
                        char[] ch = s.toCharArray();
                        char t = ch[i]; ch[i] = ch[j]; ch[j] = t;
                        String ts = new String(ch);
                        if (strs.contains(ts)) { edges.get(s).add(ts); edges.get(ts).add(s); }
                    }
            }
        } else {
            // 分支二：两两比较，相同字符数 == len-2 视为相似
            for (int a = 0; a < n; a++)
                for (int b = a + 1; b < n; b++) {
                    int same = 0;
                    for (int i = 0; i < L; i++)
                        if (uniq.get(a).charAt(i) == uniq.get(b).charAt(i)) same++;
                    if (same == L - 2) {
                        edges.get(uniq.get(a)).add(uniq.get(b));
                        edges.get(uniq.get(b)).add(uniq.get(a));
                    }
                }
        }
        Set<String> visited = new HashSet<>();
        int res = 0;
        for (String s : uniq) {
            if (visited.contains(s)) continue;
            res++;
            Deque<String> stack = new ArrayDeque<>();
            stack.push(s);
            visited.add(s);
            while (!stack.isEmpty()) {
                String cur = stack.pop();
                for (String v : edges.get(cur))
                    if (!visited.contains(v)) { visited.add(v); stack.push(v); }
            }
        }
        return res;
    }
}
