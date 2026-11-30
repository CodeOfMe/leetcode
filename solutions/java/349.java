// 349. Intersection of Two Arrays
import java.util.*;

class Solution {
    // 忠实还原 Python 里 list(set(nums1) & set(nums2))：转集合求交集再转回列表。
    public int[] intersection(int[] nums1, int[] nums2) {
        Set<Integer> s1 = new HashSet<>();
        for (int x : nums1) s1.add(x);
        Set<Integer> inter = new LinkedHashSet<>();
        for (int x : nums2) {
            if (s1.contains(x)) inter.add(x);
        }
        int[] res = new int[inter.size()];
        int i = 0;
        for (int x : inter) res[i++] = x;
        return res;
    }
}
