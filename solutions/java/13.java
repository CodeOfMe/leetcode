// 13. Roman to Integer
import java.util.*;
class Solution {
    // 反向遍历：当前值小于后一位则减，否则加（初始后一位视为 'I'）
    public int romanToInt(String s) {
        Map<Character, Integer> table = new HashMap<>();
        table.put('M', 1000); table.put('D', 500); table.put('C', 100);
        table.put('L', 50); table.put('X', 10); table.put('V', 5); table.put('I', 1);
        int sm = 0, pre = table.get('I');
        for (int i = s.length() - 1; i >= 0; i--) {
            int v = table.get(s.charAt(i));
            if (v < pre) sm -= v; else sm += v;
            pre = v;
        }
        return sm;
    }
}
