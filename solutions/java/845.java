// 845. Longest Mountain in Array
import java.util.*;
class Solution {
    // 枚举山顶 i（比左右邻居都大），向两侧扩展找边界，更新最长山脉长度。
    public int longestMountain(int[] arr) {
        int res = 0, n = arr.length;
        for (int i = 1; i + 1 < n; i++) {
            if (arr[i] > arr[i - 1] && arr[i] > arr[i + 1]) {
                int l = i, r = i;
                while (l > 0 && arr[l] > arr[l - 1]) l--;        // 向左找递增起点
                while (r + 1 < n && arr[r] > arr[r + 1]) r++;    // 向右找递减终点
                res = Math.max(res, r - l + 1);
            }
        }
        return res;
    }
}
