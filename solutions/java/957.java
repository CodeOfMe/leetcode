// 957. Prison Cells After N Days
import java.util.*;
class Solution {
    public int[] prisonAfterNDays(int[] cells, int N) {
        int n = cells.length, cur = 0;
        for (int i = 0; i < n; i++) if (cells[i] != 0) cur |= (1 << i);
        Map<Integer, Integer> dayOf = new HashMap<>(); // 状态 -> 天数
        Map<Integer, Integer> state = new HashMap<>(); // 天数 -> 状态
        int day = 0;
        while (!dayOf.containsKey(cur)) {
            dayOf.put(cur, day);
            state.put(day, cur);
            if (day == N) return toVec(cur, n);
            day++;
            int nxt = 0;                        // 两端恒 0，内部看两侧
            for (int i = 1; i < n - 1; i++) {
                int a = (cur >> (i - 1)) & 1, b = (cur >> (i + 1)) & 1;
                if (a == b) nxt |= (1 << i);
            }
            cur = nxt;
        }
        int start = dayOf.get(cur), period = day - start;
        int target = start + (N - start) % period;
        return toVec(state.get(target), n);
    }
    int[] toVec(int mask, int n) {
        int[] r = new int[n];
        for (int i = 0; i < n; i++) r[i] = (mask >> i) & 1;
        return r;
    }
}
