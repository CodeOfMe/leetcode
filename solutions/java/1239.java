// 1239. Maximum Length of a Concatenation of String with Unique Characters
import java.util.*;
class Solution {
    // 把字符串编码成 26 位掩码；若自身含重复字符返回 -1（对应 Python 的 filter）
    static int toMask(String s) {
        int mask = 0;
        for (int i = 0; i < s.length(); i++) {
            int bit = 1 << (s.charAt(i) - 'a');
            if ((mask & bit) != 0) return -1;
            mask |= bit;
        }
        return mask;
    }

    public int maxLength(List<String> arr) {
        // 初始化队列，包含空字符串（用掩码 + 长度表示）
        List<int[]> bfs = new ArrayList<>();
        bfs.add(new int[]{0, 0});

        for (String b : arr) {
            int bmask = toMask(b);
            if (bmask < 0) continue;              // 过滤掉含重复字符的字符串
            int blen = b.length();

            // bfs += [a + b for a in bfs if not set(a) & set(b)]
            int cur = bfs.size();
            for (int j = 0; j < cur; j++) {
                int[] a = bfs.get(j);
                if ((a[0] & bmask) != 0) continue; // 有交集则不能拼接
                bfs.add(new int[]{a[0] | bmask, a[1] + blen});
            }
        }

        int res = 0; // 返回最长字符串的长度
        for (int[] p : bfs) res = Math.max(res, p[1]);
        return res;
    }
}
