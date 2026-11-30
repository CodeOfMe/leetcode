// 467. Unique Substrings in Wraparound String
import java.util.*;
class Solution {
    // 统计每个字符作为结尾的最长缠绕子串长度，最后求和。
    // Python 的 (ord(j)-ord(i)) % 26 == 1 对负数取模非负，等价于 diff==1 或 diff==-25（z->a）。
    public int findSubstringInWraproundString(String p) {
        int[] res = new int[26];
        // 初始化：出现过的字符至少为 1（对应 Python 的 {i:1 for i in p}）
        for (int i = 0; i < p.length(); i++) res[p.charAt(i) - 'a'] = 1;

        int l = 1;
        for (int i = 0; i + 1 < p.length(); i++) {
            int diff = p.charAt(i + 1) - p.charAt(i);
            // 判断是否构成缠绕序列，并更新当前子串长度
            l = (diff == 1 || diff == -25) ? l + 1 : 1;
            // 更新结果数组中每个字符的最大子串长度
            int idx = p.charAt(i + 1) - 'a';
            res[idx] = Math.max(res[idx], l);
        }

        int sum = 0;
        for (int v : res) sum += v;
        return sum;
    }
}
