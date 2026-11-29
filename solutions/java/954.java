// 954. Array of Doubled Pairs
import java.util.*;
class Solution {
    public boolean canReorderDoubled(int[] A) {
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int x : A) cnt.merge(x, 1, Integer::sum);
        Integer[] sorted = new Integer[A.length];
        for (int i = 0; i < A.length; i++) sorted[i] = A[i];
        Arrays.sort(sorted, (x, y) -> Integer.compare(Math.abs(x), Math.abs(y))); // 按绝对值
        for (int a : sorted) {
            if (cnt.getOrDefault(a, 0) > 0 && cnt.getOrDefault(a * 2, 0) > 0) { // 与 2a 配对
                cnt.merge(a, -1, Integer::sum);
                cnt.merge(a * 2, -1, Integer::sum);
            } else if (cnt.getOrDefault(a, 0) > 0 && a % 2 == 0 && cnt.getOrDefault(a / 2, 0) > 0) { // 与 a/2 配对
                cnt.merge(a, -1, Integer::sum);
                cnt.merge(a / 2, -1, Integer::sum);
            }
        }
        for (int a : A) if (cnt.get(a) != 0) return false;
        return true;
    }
}
