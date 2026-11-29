// 818. Race Car
import java.util.*;
class Solution {
    // BFS 分层搜索：状态是 (位置, 速度)，每层 cnt 加一；
    // 每步要么加速 (pos+speed, speed*2)，要么原地反向 (pos, ±1)。
    // 位置超出 [-20000, 20000] 的状态直接丢弃。
    private static long key(int pos, int speed) {
        return ((long) pos << 32) ^ (speed & 0xffffffffL);
    }

    public int racecar(int target) {
        Queue<int[]> q = new LinkedList<>();
        q.add(new int[]{0, 1});
        Set<Long> used = new HashSet<>();
        used.add(key(0, 1));
        int cnt = 0;
        while (!q.isEmpty()) {
            int sz = q.size();
            for (int t = 0; t < sz; t++) {
                int[] cur = q.poll();
                int pos = cur[0], speed = cur[1];
                if (pos == target) return cnt;
                if (pos > 20000 || -20000 > pos) continue;
                long k1 = key(pos + speed, speed * 2);
                if (!used.contains(k1)) { used.add(k1); q.add(new int[]{pos + speed, speed * 2}); }
                if (speed > 0) {
                    long k2 = key(pos, -1);
                    if (!used.contains(k2)) { used.add(k2); q.add(new int[]{pos, -1}); }
                } else if (speed < 0) {
                    long k3 = key(pos, 1);
                    if (!used.contains(k3)) { used.add(k3); q.add(new int[]{pos, 1}); }
                }
            }
            cnt += 1;
        }
        return -1;
    }
}
