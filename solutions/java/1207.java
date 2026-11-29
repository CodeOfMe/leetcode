// 1207. Unique Number of Occurrences
import java.util.*;
class Solution {
    // 统计每个数字出现次数，再检查这些次数是否唯一
    public boolean uniqueOccurrences(int[] arr) {
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int x : arr) cnt.merge(x, 1, Integer::sum);
        Set<Integer> seen = new HashSet<>();
        for (int v : cnt.values())
            if (!seen.add(v)) return false; // 次数重复
        return true;
    }
}
