// 423. 从英文中重建数字
import java.util.*;
class Solution {
    public String originalDigits(String s) {
        // 统计每个字母的出现次数
        int[] cnt = new int[26];
        for (int i = 0; i < s.length(); i++) cnt[s.charAt(i) - 'a']++;
        StringBuilder res = new StringBuilder();
        res.append("0".repeat(cnt['z' - 'a']));                          // 0
        res.append("1".repeat(cnt['o' - 'a'] - cnt['z' - 'a'] - cnt['w' - 'a'] - cnt['u' - 'a'])); // 1
        res.append("2".repeat(cnt['w' - 'a']));                          // 2
        res.append("3".repeat(cnt['h' - 'a'] - cnt['g' - 'a']));         // 3
        res.append("4".repeat(cnt['u' - 'a']));                          // 4
        res.append("5".repeat(cnt['f' - 'a'] - cnt['u' - 'a']));         // 5
        res.append("6".repeat(cnt['x' - 'a']));                          // 6
        res.append("7".repeat(cnt['s' - 'a'] - cnt['x' - 'a']));         // 7
        res.append("8".repeat(cnt['g' - 'a']));                          // 8
        res.append("9".repeat(cnt['i' - 'a'] - cnt['x' - 'a'] - cnt['g' - 'a'] - cnt['f' - 'a'] + cnt['u' - 'a'])); // 9
        return res.toString();
    }
}
