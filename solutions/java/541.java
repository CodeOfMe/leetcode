// 541. Reverse String II
import java.util.*;
class Solution {
    // 忠实移植 Python：每 2k 个字符一段，反转段内前 k 个字符（不足则全部反转）。
    public String reverseStr(String s, int k) {
        char[] arr = s.toCharArray();
        int n = arr.length;
        for (int i = 0; i < n; i += 2 * k) {
            int l = i;
            int r = Math.min(i + k, n) - 1;
            while (l < r) {
                char t = arr[l]; arr[l] = arr[r]; arr[r] = t;
                l++; r--;
            }
        }
        return new String(arr);
    }
}
