// 712. Minimum ASCII Delete Sum for Two Strings
import java.util.*;
class Solution {
    public int minimumDeleteSum(String s1, String s2) {
        int l1 = s1.length() + 1, l2 = s2.length() + 1;
        int[][] d = new int[l1][l2];
        for (int i = 1; i < l1; i++) {
            for (int j = 1; j < l2; j++) {
                int c1 = s1.charAt(i - 1), c2 = s2.charAt(j - 1);
                if (s1.charAt(i - 1) == s2.charAt(j - 1)) {
                    d[i][j] = d[i - 1][j - 1];
                } else {
                    d[i][j] = Math.min(Math.min(d[i - 1][j] + c1, d[i][j - 1] + c2), d[i - 1][j - 1] + c1 + c2);
                }
            }
        }
        return d[l1 - 1][l2 - 1];
    }
}
