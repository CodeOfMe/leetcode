// 738. Monotone Increasing Digits
import java.util.*;
class Solution {
    public int monotoneIncreasingDigits(int N) {
        // 解题思路：从左向右遍历数字的每一位，记录第一个不满足单调递增的"起点"位置 pos。
        // 一旦发现某位比前一位小，则把该起点位的值减 1，并将其右边所有位变为 9。
        String n = String.valueOf(N);
        int pos = 0;
        for (int i = 0; i < n.length(); i++) {
            // 如果当前位比前一位小，则需要调整数字使其单调递增
            if (i > 0 && n.charAt(i) < n.charAt(i - 1)) {
                if (n.charAt(pos) > '1') {
                    String left = n.substring(0, pos);
                    String mid = String.valueOf(n.charAt(pos) - '0' - 1);
                    String right = repeat('9', n.length() - 1 - pos);
                    return Integer.parseInt(left + mid + right);
                } else {
                    return Integer.parseInt(repeat('9', n.length() - 1 - pos));
                }
            }
            // 记录第一个不满足单调递增的位置（即出现"上升"的位置）
            else if (i > 0 && n.charAt(i) != n.charAt(i - 1)) {
                pos = i;
            }
        }
        return N;
    }

    private String repeat(char c, int cnt) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < cnt; i++) sb.append(c);
        return sb.toString();
    }
}
