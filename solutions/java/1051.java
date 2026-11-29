// 1051. Height Checker
import java.util.*;

class Solution {
    // 比较原数组与排序后数组的不同位置数
    public int heightChecker(int[] heights) {
        int[] sorted = heights.clone();
        Arrays.sort(sorted);
        int res = 0;
        for (int i = 0; i < heights.length; i++)
            if (heights[i] != sorted[i]) res++;
        return res;
    }
}
