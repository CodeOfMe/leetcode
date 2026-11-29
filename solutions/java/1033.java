// 1033. Moving Stones Until Consecutive
import java.util.*;

class Solution {
    public List<Integer> numMovesStones(int a, int b, int c) {
        // 排序，保证 a <= b <= c
        int[] s = {a, b, c};
        Arrays.sort(s);
        a = s[0];
        b = s[1];
        c = s[2];

        int m1 = b - 1 - a;   // a 与 b 之间的空位数
        int m2 = c - b - 1;   // b 与 c 之间的空位数

        // 有一侧只差一个空位时，一步即可补齐，最小次数为 1
        if (a + 2 == b || b + 2 == c) {
            return Arrays.asList(1, m1 + m2);
        }

        int n1 = (b - 1 > a) ? 1 : 0;   // 左侧有空位则需要一次移动
        int n2 = (b + 1 < c) ? 1 : 0;   // 右侧有空位则需要一次移动
        return Arrays.asList(n1 + n2, m1 + m2);
    }
}
