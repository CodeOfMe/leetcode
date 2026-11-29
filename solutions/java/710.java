// 710. Random Pick with Blacklist (忠实还原 Python 顺序挑选逻辑)
import java.util.*;
class Solution {
    // 黑名单与已用集合
    private Set<Integer> forbidden = new HashSet<>();
    private Set<Integer> used = new HashSet<>();
    private int n, cur;

    public Solution(int N, int[] blacklist) {
        n = N; cur = 0;
        for (int v : blacklist) forbidden.add(v);
    }

    public int pick() {
        while (forbidden.contains(cur)) cur++; // 跳过禁止数字
        int num;
        if (cur < n) { num = cur; cur++; }
        else {
            Iterator<Integer> it = used.iterator();
            num = it.next();   // 取已用集合之一
            it.remove();
        }
        used.add(num);   // 加入已用集合
        return num;
    }
}
