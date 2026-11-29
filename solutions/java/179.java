// 179. Largest Number
import java.util.*;
class Solution {
    // 转成字符串后按 "a+b" 与 "b+a" 的字典序排序（降序拼接），最后去前导零
    public String largestNumber(int[] nums) {
        String[] s = new String[nums.length];
        for (int i = 0; i < nums.length; i++) s[i] = String.valueOf(nums[i]);
        Arrays.sort(s, (a, b) -> (b + a).compareTo(a + b));
        StringBuilder sb = new StringBuilder();
        for (String x : s) sb.append(x);
        String res = sb.toString();
        // 去掉前导零（全零时保留一个 "0"）
        int p = 0;
        while (p + 1 < res.length() && res.charAt(p) == '0') p++;
        return res.substring(p);
    }
}
