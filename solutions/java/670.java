// 670. Maximum Swap
import java.util.*;

class Solution {
    // 枚举所有 i<j 的交换机会，取能得到的最大数字
    public int maximumSwap(int num) {
        char[] s = Integer.toString(num).toCharArray();
        int res = num;
        for (int i = 0; i < s.length - 1; i++) {
            for (int j = i + 1; j < s.length; j++) {
                if (s[j] > s[i]) {
                    // 交换位置 i 与 j 上的数字后组成新数
                    char[] t = s.clone();
                    char tmp = t[i]; t[i] = t[j]; t[j] = tmp;
                    int v = Integer.parseInt(new String(t));
                    if (v > res) res = v;
                }
            }
        }
        return res;
    }
}
