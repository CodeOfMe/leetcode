// 1189. Maximum Number of Balloons
import java.util.*;
class Solution {
    // 统计各关键字符出现次数，除以 "balloon" 中对应字符数量，取最小值
    public int maxNumberOfBalloons(String text) {
        int[] cnt = new int[26];
        for (char c : text.toCharArray()) cnt[c - 'a']++;
        // "ballo" 对应 'b','a','l','o' 在 "balloon" 中的次数：1,1,2,2
        int res = cnt['b' - 'a'];
        res = Math.min(res, cnt['a' - 'a']);
        res = Math.min(res, cnt['l' - 'a'] / 2);
        res = Math.min(res, cnt['o' - 'a'] / 2);
        res = Math.min(res, cnt['n' - 'a']);
        return res;
    }
}
