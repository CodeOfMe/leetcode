// 888. Fair Candy Swap
import java.util.*;
class Solution {
    public int[] fairCandySwap(int[] A, int[] B) {
        Set<Integer> a = new HashSet<>();          // 集合 A
        int sumA = 0, sumB = 0;
        for (int v : A) { a.add(v); sumA += v; }
        for (int v : B) sumB += v;
        int diff = (sumA - sumB) / 2;              // 双方糖果差值的一半
        for (int c : B)
            if (a.contains(c + diff)) return new int[]{c + diff, c};  // c+diff 在 A 中
        return new int[0];
    }
}
