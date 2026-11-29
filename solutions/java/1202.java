// 1202. Smallest String With Swaps
import java.util.*;
class Solution {
    int[] p;
    private int find(int x) {
        if (x != p[x]) p[x] = find(p[x]); // 路径压缩
        return p[x];
    }
    private void union(int x, int y) { p[find(x)] = find(y); }

    // 并查集按连通分量收集字符，排序后按位置取最小字符
    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();
        p = new int[n];
        for (int i = 0; i < n; i++) p[i] = i;
        for (List<Integer> pr : pairs) union(pr.get(0), pr.get(1));

        Map<Integer, PriorityQueue<Character>> m = new HashMap<>(); // 连通分量 -> 字符堆
        for (int i = 0; i < n; i++)
            m.computeIfAbsent(find(i), k -> new PriorityQueue<>()).add(s.charAt(i));

        StringBuilder res = new StringBuilder();
        for (int i = 0; i < n; i++)
            res.append(m.get(find(i)).poll()); // 每次取最小字符
        return res.toString();
    }
}
