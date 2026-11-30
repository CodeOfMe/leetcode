// 38. Count and Say
import java.util.*;
class Solution {
    public String countAndSay(int n) {
        // 初始字符串为 "1"，循环 n-1 次生成第 n 个序列
        String curr = "1";
        for (int i = 0; i < n - 1; i++) {
            StringBuilder tmp = new StringBuilder();
            int cnt = 1;
            // 遍历当前字符串的每一个字符，做游程编码
            for (int j = 0; j < curr.length(); j++) {
                if (j > 0 && curr.charAt(j - 1) == curr.charAt(j)) {
                    cnt += 1;
                } else if (j > 0) {
                    tmp.append(cnt);
                    tmp.append(curr.charAt(j - 1));
                    cnt = 1;
                }
                if (j == curr.length() - 1) {
                    tmp.append(cnt);
                    tmp.append(curr.charAt(j));
                }
            }
            curr = tmp.toString();
        }
        return curr;
    }
}
