// 22. Generate Parentheses
import java.util.*;
class Solution {
    // 逐层展开 (l, r, s)，每步能加左括号(l+1<=n)或右括号(l>r)。忠实还原 Python 的 BFS。
    public List<String> generateParenthesis(int n) {
        List<int[]> ls = new ArrayList<>();  // l
        List<int[]> rs = new ArrayList<>();  // r
        List<String> ss = new ArrayList<>(); // s
        ls.add(new int[]{0}); rs.add(new int[]{0}); ss.add("");
        for (int c = 0; c < 2 * n; c++) {
            List<int[]> nl = new ArrayList<>(), nr = new ArrayList<>();
            List<String> ns = new ArrayList<>();
            for (int i = 0; i < ls.size(); i++) {
                int l = ls.get(i)[0], r = rs.get(i)[0]; String s = ss.get(i);
                if (l + 1 <= n) { nl.add(new int[]{l + 1}); nr.add(new int[]{r}); ns.add(s + "("); }
                if (l - r != 0) { nl.add(new int[]{l}); nr.add(new int[]{r + 1}); ns.add(s + ")"); }
            }
            ls = nl; rs = nr; ss = ns;
        }
        return ss;
    }
}
