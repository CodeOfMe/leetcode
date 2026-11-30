// 455. Assign Cookies
import java.util.*;
class Solution {
    // 贪心：升序排序后，最小需求配最小可满足的饼干（等价于 Python 降序后从尾部 pop）
    public int findContentChildren(int[] g, int[] s) {
        Arrays.sort(g);
        Arrays.sort(s);
        int i = 0, j = 0, res = 0;
        while (i < g.length && j < s.length) {
            if (g[i] <= s[j]) { res++; i++; j++; }
            else { j++; }
        }
        return res;
    }
}
