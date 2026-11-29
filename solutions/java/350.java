// 350. Intersection of three arrays (忠实移植 python3/350.py)
// Python 用 Counter 求三对多重集交集 (1&2)+(2&3)+(1&3) 拼接
import java.util.*;
class Solution {
    // 计算 A 与 B 的多重集交集（每个元素出现 min(countA,countB) 次），追加到 out
    private void pairwise(List<Integer> A, List<Integer> B, List<Integer> out) {
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int x : A) cnt.merge(x, 1, Integer::sum);
        for (int x : B) {
            int c = cnt.getOrDefault(x, 0);
            if (c > 0) { out.add(x); cnt.put(x, c - 1); }
        }
    }

    public List<Integer> intersect(List<Integer> nums1, List<Integer> nums2, List<Integer> nums3) {
        List<Integer> res = new ArrayList<>();
        pairwise(nums1, nums2, res);
        pairwise(nums2, nums3, res);
        pairwise(nums1, nums3, res);
        return res;
    }
}
