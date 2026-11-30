// 93. Restore IP Addresses
import java.util.*;

class Solution {
    // 恢复给定字符串为有效的 IP 地址，返回所有可能的有效 IP 地址
    public List<String> restoreIpAddresses(String s) {
        List<String> res = new ArrayList<>();
        if (s.length() > 12) return res;

        // 初始状态，当前位置为 0，路径为空字符串；用两个并行数组保存 cur 与 st
        List<Integer> curList = new ArrayList<>();
        List<String> stList = new ArrayList<>();
        curList.add(0);
        stList.add("");

        for (int idx = 0; idx < s.length(); idx++) {
            List<Integer> newCur = new ArrayList<>();
            List<String> newSt = new ArrayList<>();
            int c = s.charAt(idx) - '0';
            for (int t = 0; t < curList.size(); t++) {
                int cur = curList.get(t);
                String st = stList.get(t);
                // 如果当前数字加上新字符后的值小于等于 255，则可以不加点继续拼接
                if (cur * 10 + c <= 255 && !(st.length() > 0 && st.charAt(st.length() - 1) == '0' && cur == 0)) {
                    newCur.add(cur * 10 + c);
                    newSt.add(st + c);
                }
                // 如果路径已非空，添加分隔符开启新的一段
                if (!st.isEmpty()) {
                    newCur.add(c);
                    newSt.add(st + "." + c);
                }
            }
            curList = newCur;
            stList = newSt;
        }

        for (String st : stList) {
            int dots = 0;
            for (int i = 0; i < st.length(); i++)
                if (st.charAt(i) == '.') dots++;
            if (dots == 3) res.add(st); // 过滤出有效的 IP 地址（共 4 部分）
        }
        return res;
    }
}
