// 852. Peak Index in a Mountain Array
import java.util.*;

class Solution {
    // 找到最大值对应的索引即为峰值索引
    public int peakIndexInMountainArray(int[] arr) {
        int mx = arr[0], idx = 0;
        for (int i = 1; i < arr.length; i++) {
            if (arr[i] > mx) { mx = arr[i]; idx = i; }
        }
        return idx;
    }
}
