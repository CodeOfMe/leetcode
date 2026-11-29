// 761. Special Binary String
import java.util.*;
class Solution {
    public String makeLargestSpecial(String s) {
        // 特殊串递归构造：扫描 s，count 归零处切出一个 "1...0" 子串，
        // 递归处理其内部，得到 '1' + 内部最大值 + '0'；最后升序排序再反转拼接。
        List<String> res = new ArrayList<>();
        int count = 0, i = 0;
        for (int j = 0; j < s.length(); j++) {
            count += (s.charAt(j) == '1') ? 1 : -1;
            if (count == 0) {
                res.add("1" + makeLargestSpecial(s.substring(i + 1, j)) + "0");
                i = j + 1;
            }
        }
        // 升序排序后反转（即降序）拼接，得到最大值
        Collections.sort(res);
        Collections.reverse(res);
        StringBuilder sb = new StringBuilder();
        for (String p : res) sb.append(p);
        return sb.toString();
    }
}
