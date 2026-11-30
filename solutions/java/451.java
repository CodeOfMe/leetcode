// 451. Sort Characters By Frequency
import java.util.*;
class Solution {
    // 统计每个字符频率，按频率降序重排
    public String frequencySort(String s) {
        Map<Character, Integer> cnt = new HashMap<>();
        for (char c : s.toCharArray()) cnt.merge(c, 1, Integer::sum);
        List<Character> keys = new ArrayList<>(cnt.keySet());
        keys.sort((a, b) -> cnt.get(b) - cnt.get(a));
        StringBuilder sb = new StringBuilder();
        for (char k : keys)
            for (int i = 0; i < cnt.get(k); i++) sb.append(k);
        return sb.toString();
    }
}
