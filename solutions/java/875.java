// 875. Koko Eating Bananas
import java.util.*;

class Solution {
    // 二分查找最小吃香蕉速度
    public int minEatingSpeed(int[] piles, int h) {
        Arrays.sort(piles);
        int l = 1, r = piles[piles.length - 1];
        while (l <= r) {
            int mid = (l + r) / 2;
            // 当前速度下吃完所有香蕉需要的时间
            long hh = 0;
            for (int p : piles) hh += (p + mid - 1) / mid;
            if (hh > h) l = mid + 1;         // 时间超过 H，需要更快
            else if (hh < h) r = mid - 1;    // 时间少于 H，可以慢一些
            else return mid;                 // 恰好等于 H，直接返回
        }
        return l;
    }
}
