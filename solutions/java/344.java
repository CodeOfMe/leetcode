// 344. Reverse String
import java.util.*;

class Solution {
    // 原地反转字符数组
    public void reverseString(char[] s) {
        // 遍历前半部分，交换 i 与对称位置末尾元素
        int n = s.length;
        for (int i = 0; i < n / 2; i++) {
            char t = s[i];
            s[i] = s[n - i - 1];
            s[n - i - 1] = t;
        }
    }
}
