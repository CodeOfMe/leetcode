// 967. 连续差相同的数字 (Numbers With Same Consecutive Differences)
import java.util.*;

class Solution {
    public List<Integer> numsSameConsecDiff(int n, int k) {
        // 初始集合包含 0 到 9
        Set<Integer> q = new HashSet<>();
        for (int i = 0; i < 10; i++) q.add(i);

        for (int step = 0; step < n - 1; step++) { // 构造长度为 N 的数
            Set<Integer> nw = new HashSet<>();
            for (int num : q) {
                int last = num % 10;
                if (num != 0 && 0 <= last + k && last + k <= 9)
                    nw.add(num * 10 + last + k);
                if (num != 0 && 0 <= last - k && last - k <= 9)
                    nw.add(num * 10 + last - k);
            }
            q = nw;
        }
        return new ArrayList<>(q);
    }
}
