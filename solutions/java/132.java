// 132. Palindrome Partitioning II
import java.util.*;
class Solution {
    public int minCut(String s) {
        int n = s.length();
        if (n == 0) return 0;
        int base = n + 1;

        // pal[i] 记录从 i 出发所有回文子串的结束位置 j+1
        List<List<Integer>> pal = new ArrayList<>();
        for (int i = 0; i < n; i++) pal.add(new ArrayList<>());
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                boolean ok = true;
                for (int a = i, b = j; a < b; a++, b--) {
                    if (s.charAt(a) != s.charAt(b)) { ok = false; break; }
                }
                if (ok) pal.get(i).add(j + 1);
            }
        }

        // 小根堆，状态打包为 cuts*base + (n-pos)，等价于按 (cuts, -pos) 升序
        PriorityQueue<Integer> q = new PriorityQueue<>();
        Set<Integer> used = new HashSet<>();
        int start = 0 * base + (n - 0);
        q.offer(start);
        used.add(start);

        while (!q.isEmpty()) {
            int key = q.poll();
            int cuts = key / base;
            int pos = n - (key % base);

            // 到达末尾：返回切割次数减一（最后一刀不需要）
            if (pos == n) return cuts - 1;

            for (int j : pal.get(pos)) {
                int nk = (cuts + 1) * base + (n - j);
                if (!used.contains(nk)) {
                    used.add(nk);
                    q.offer(nk);
                }
            }
        }
        return 0;
    }
}
