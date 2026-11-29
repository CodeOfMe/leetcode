// 187. Repeated DNA Sequences
import java.util.*;
class Solution {
    // 滑动窗口统计每个长度 10 子串的出现次数，返回出现超过一次的
    public List<String> findRepeatedDnaSequences(String s) {
        Map<String, Integer> cnt = new HashMap<>();
        List<String> res = new ArrayList<>();
        for (int i = 0; i + 10 <= s.length(); i++) {
            String sub = s.substring(i, i + 10);
            cnt.put(sub, cnt.getOrDefault(sub, 0) + 1);
            if (cnt.get(sub) == 2) res.add(sub); // 恰好第二次时加入，天然去重
        }
        return res;
    }
}
