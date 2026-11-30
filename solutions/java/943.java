// 943. Find the Shortest Superstring
import java.util.*;
class Solution {
    List<String> U = new ArrayList<>();
    int[][] ov;
    int[] succMask;
    String res;

    // 最大前缀重叠：b 的前缀落在 a 的后缀上
    int overlap(String a, String b) {
        for (int i = b.length(); i > 0; i--) {
            if (a.length() >= i && a.substring(a.length() - i).equals(b.substring(0, i)))
                return i;
        }
        return 0;
    }

    void dfs(int i, String sup, int st) {
        int n = U.size();
        StringBuilder tail = new StringBuilder();
        for (int j = 0; j < n; j++) if ((st & (1 << j)) != 0) tail.append(U.get(j));
        String cand = sup + tail.toString();
        if (cand.length() < res.length()) res = cand;
        if (st == 0) return;
        boolean hasFollow = false;
        if (i >= 0)
            for (int j = 0; j < n; j++)
                if ((st & (1 << j)) != 0 && (succMask[i] & (1 << j)) != 0) { hasFollow = true; break; }
        if (i >= 0 && hasFollow) {
            for (int j = 0; j < n; j++)
                if ((st & (1 << j)) != 0 && (succMask[i] & (1 << j)) != 0)
                    dfs(j, sup + U.get(j).substring(ov[i][j]), st & ~(1 << j));
        } else {
            for (int nex = 0; nex < n; nex++) if ((st & (1 << nex)) != 0) {
                for (int j = 0; j < n; j++)
                    if ((st & (1 << j)) != 0 && j != nex && (succMask[nex] & (1 << j)) != 0)
                        dfs(j, sup + U.get(nex) + U.get(j).substring(ov[nex][j]),
                            st & ~((1 << nex) | (1 << j)));
            }
        }
    }

    public String shortestSuperstring(String[] A) {
        // 去重，等价 set(A)
        for (String s : A) if (!U.contains(s)) U.add(s);
        int n = U.size();
        ov = new int[n][n];
        succMask = new int[n];
        for (int i = 0; i < n; i++) {
            int best = -1;
            for (int j = 0; j < n; j++) if (i != j) {
                ov[i][j] = overlap(U.get(i), U.get(j));
                if (ov[i][j] > best) { best = ov[i][j]; succMask[i] = 1 << j; }
                else if (ov[i][j] == best) succMask[i] |= 1 << j;
            }
        }
        StringBuilder init = new StringBuilder();
        for (String s : A) init.append(s);
        res = init.toString();
        int full = (1 << n) - 1;
        for (int i = 0; i < n; i++) dfs(i, U.get(i), full & ~(1 << i));
        return res;
    }
}
