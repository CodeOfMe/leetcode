// 936. Stamping The Sequence
import java.util.*;
class Solution {
    // 反向前向：每次找一个能与目标匹配的 stamp 窗口，将覆盖位置标 '*'
    boolean okay(String s, String stamp) {
        boolean ret = false;
        for (int i = 0; i < stamp.length(); i++) {
            char c1 = s.charAt(i), c2 = stamp.charAt(i);
            if (c1 == '*') continue;
            else if (c1 != c2) return false;
            else ret = true;
        }
        return ret;
    }

    public int[] movesToStamp(String stamp, String target) {
        int m = stamp.length(), n = target.length();
        char[] t = target.toCharArray();
        int move = 0, mx = 10 * n;
        LinkedList<Integer> arr = new LinkedList<>();
        while (move < mx) {
            int pre = move;
            for (int i = 0; i <= n - m; i++) {
                if (okay(new String(t, i, m), stamp)) {
                    move++;
                    arr.addFirst(i);
                    for (int k = 0; k < m; k++) t[i + k] = '*';
                }
            }
            boolean done = true;
            for (int i = 0; i < n; i++) if (t[i] != '*') { done = false; break; }
            if (done) {
                int[] res = new int[arr.size()];
                int idx = 0;
                for (int v : arr) res[idx++] = v;
                return res;
            }
            if (move == pre) break;
        }
        return new int[0];
    }
}
