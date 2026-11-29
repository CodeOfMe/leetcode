// 806. Number of Lines To Write String
import java.util.*;
class Solution {
    public int[] numberOfLines(int[] widths, String s) {
        int left = 0;
        int lines = 1;
        for (char c : s.toCharArray()) {
            int w = widths[c - 'a'];
            if (left + w <= 100) {
                left += w;
            } else {
                lines += 1;
                left = w;
            }
        }
        return new int[]{lines, left};
    }
}
