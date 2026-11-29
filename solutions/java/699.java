// 699. Falling Squares
import java.util.*;
class Solution {
    // 维护按左边界有序的位置数组 pos 与对应高度数组 height，用二分定位覆盖区间
    public List<Integer> fallingSquares(int[][] positions) {
        List<Integer> pos = new ArrayList<>();
        List<Integer> height = new ArrayList<>();
        List<Integer> res = new ArrayList<>();
        pos.add(0);
        height.add(0);
        int maxH = 0;

        for (int[] p : positions) {
            int left = p[0], side = p[1];
            int i = upperBound(pos, left);          // bisect_right(pos, left)
            int j = lowerBound(pos, left + side);   // bisect_left(pos, left+side)
            int high = 0;
            if (i - 1 < j)
                for (int a = i - 1; a < j; a++)
                    high = Math.max(high, height.get(a));
            high += side;

            int lastH = height.get(j - 1);
            for (int a = j - 1; a >= i; a--) { pos.remove(a); height.remove(a); }
            pos.add(i, left + side); height.add(i, lastH);
            pos.add(i, left); height.add(i, high);

            maxH = Math.max(maxH, high);
            res.add(maxH);
        }
        return res;
    }

    int lowerBound(List<Integer> pos, int x) {
        int lo = 0, hi = pos.size();
        while (lo < hi) { int mid = (lo + hi) / 2; if (pos.get(mid) < x) lo = mid + 1; else hi = mid; }
        return lo;
    }
    int upperBound(List<Integer> pos, int x) {
        int lo = 0, hi = pos.size();
        while (lo < hi) { int mid = (lo + hi) / 2; if (pos.get(mid) <= x) lo = mid + 1; else hi = mid; }
        return lo;
    }
}
