// 474. Ones And Zeroes
import java.util.*;
class Solution {
    int[] st, c0, c1; // 去重字符串的剩余计数与 0/1 个数
    int m, n, total, res;
    Set<String> memo; // (zeros,ones,cnt) 记忆键

    // DFS：zeros/ones 剩余配额，cnt 已选数量
    void dfs(int zeros, int ones, int cnt) {
        String key = zeros + "," + ones + "," + cnt;
        if (!memo.contains(key)) {
            if (cnt > res) res = cnt;
            if (zeros != 0 || ones != 0) {
                for (int i = 0; i < st.length; i++) {
                    if (st[i] != 0 && c0[i] <= zeros && c1[i] <= ones) {
                        st[i] -= 1;
                        dfs(zeros - c0[i], ones - c1[i], cnt + 1);
                        st[i] += 1;
                    }
                }
            }
            memo.add(key);
        }
    }

    public int findMaxForm(String[] strs, int m, int n) {
        this.m = m; this.n = n; total = strs.length; res = 0;
        // 去重并统计每个串 0/1 个数（Counter(strs)）
        Map<String, Integer> idx = new HashMap<>();
        List<Integer> stL = new ArrayList<>(), c0L = new ArrayList<>(), c1L = new ArrayList<>();
        for (String s : strs) {
            Integer id = idx.get(s);
            if (id == null) {
                int z = 0, o = 0;
                for (char ch : s.toCharArray()) { if (ch == '0') z++; else if (ch == '1') o++; }
                id = stL.size();
                idx.put(s, id);
                stL.add(0); c0L.add(z); c1L.add(o);
            }
            stL.set(id, stL.get(id) + 1);
        }
        st = new int[stL.size()]; c0 = new int[stL.size()]; c1 = new int[stL.size()];
        for (int i = 0; i < stL.size(); i++) { st[i] = stL.get(i); c0[i] = c0L.get(i); c1[i] = c1L.get(i); }
        memo = new HashSet<>();
        dfs(m, n, 0);
        return res;
    }
}
