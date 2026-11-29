// 718. Maximum Length of Repeated Subarray
import java.util.*;
class Solution {
    // 忠实还原 Python 的字符串匹配思路：A 用分隔符 X 包裹，逐步把 B 拼进 sub，
    // 若 sub 是 A 的子串则匹配长度加一，否则去掉最旧的一个元素。
    public int findLength(int[] A, int[] B) {
        StringBuilder sb = new StringBuilder("X");
        for (int x : A) sb.append(x).append("X");
        String sa = sb.toString();

        String sub = "X";
        int res = 0;
        for (int x : B) {
            sub += x + "X";
            if (sa.contains(sub)) {
                res += 1;
            } else {
                // 去掉最旧的一个元素：从 sub[1:] 中第一个 X 处截取
                int pos = sub.indexOf('X', 1);
                sub = sub.substring(pos);
            }
        }
        return res;
    }
}
