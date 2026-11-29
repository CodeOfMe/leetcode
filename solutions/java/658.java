// 658. Find K Closest Elements
import java.util.*;
class Solution {
    // 找到插入位置后向两侧扩展，比较与 x 的距离选出 k 个最近元素
    public List<Integer> findClosestElements(int[] arr, int k, int x) {
        int n = arr.length;
        int ind = Arrays.binarySearch(arr, x);
        if (ind < 0) ind = -ind - 1; // bisect_left

        if (ind > 0 && ind < n && x - arr[ind - 1] < arr[ind] - x) ind--;

        int l = ind, r = ind + 1;
        for (int t = 0; t < k - 1; t++) {
            if (r >= n || (l > 0 && x - arr[l - 1] <= arr[r] - x)) l--;
            else r++;
        }
        List<Integer> res = new ArrayList<>();
        for (int i = l; i < r; i++) res.add(arr[i]);
        return res;
    }
}
