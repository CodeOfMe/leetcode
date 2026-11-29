// 1200. Minimum Absolute Difference
import java.util.*;
class Solution {
    // 排序后求相邻元素最小绝对差，返回所有达到该差值的相邻对
    public List<List<Integer>> minimumAbsDifference(int[] arr) {
        Arrays.sort(arr);
        int mn = Integer.MAX_VALUE;
        for (int i = 0; i + 1 < arr.length; i++)
            mn = Math.min(mn, arr[i + 1] - arr[i]);
        List<List<Integer>> res = new ArrayList<>();
        for (int i = 0; i + 1 < arr.length; i++)
            if (arr[i + 1] - arr[i] == mn)
                res.add(Arrays.asList(arr[i], arr[i + 1]));
        return res;
    }
}
