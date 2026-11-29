// 475. Heaters
import java.util.*;
class Solution {
    // 对供暖器排序后，对每个房屋二分查找最近的供暖器，取最大半径
    public int findRadius(int[] houses, int[] heaters) {
        Arrays.sort(heaters);
        int r = 0;
        for (int h : houses) {
            // bisect_left：第一个 >= h 的位置
            int ind = Arrays.binarySearch(heaters, h);
            if (ind < 0) ind = -ind - 1;
            if (ind == heaters.length) {
                r = Math.max(r, h - heaters[heaters.length - 1]);
            } else if (ind == 0) {
                r = Math.max(r, heaters[0] - h);
            } else {
                r = Math.max(r, Math.min(heaters[ind] - h, h - heaters[ind - 1]));
            }
        }
        return r;
    }
}
