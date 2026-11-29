// 752. Open the Lock
import java.util.*;
class Solution {
    public int openLock(String[] deadends, String target) {
        // 广度优先搜索所有转盘状态。moved 是已访问/禁用集合，逐层扩展直到命中 target。
        // 状态是 4 位数字串，用整数 0..9999 编码，配 visited 数组。
        boolean[] moved = new boolean[10000];
        for (String d : deadends) moved[atoi4(d)] = true;
        if (moved[0]) return -1;          // 起始状态 "0000" 在禁用列表中直接失败
        int tgt = atoi4(target);
        if (tgt == 0) return 0;

        // 每一位 +1/-1 的转盘移动表
        int[][] move = new int[10][2];
        for (int i = 0; i < 10; i++) { move[i][0] = (i + 1) % 10; move[i][1] = (i + 9) % 10; }

        List<Integer> q = new ArrayList<>();
        q.add(0);
        moved[0] = true;
        int cnt = 0;
        while (!q.isEmpty()) {
            cnt++;
            List<Integer> newq = new ArrayList<>();
            for (int s : q) {
                int[] d = {s / 1000, (s / 100) % 10, (s / 10) % 10, s % 10};
                for (int i = 0; i < 4; i++) {
                    int orig = d[i];
                    for (int k = 0; k < 2; k++) {
                        d[i] = move[orig][k];
                        int cur = d[0] * 1000 + d[1] * 100 + d[2] * 10 + d[3];
                        if (!moved[cur]) {
                            if (cur == tgt) return cnt;
                            moved[cur] = true;
                            newq.add(cur);
                        }
                    }
                    d[i] = orig;
                }
            }
            q = newq; // 更新队列为当前新的转盘状态列表
        }
        return -1;
    }

    private int atoi4(String s) {
        int v = 0;
        for (char c : s.toCharArray()) v = v * 10 + (c - '0');
        return v;
    }
}
