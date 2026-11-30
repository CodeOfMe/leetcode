// 973. K Closest Points to Origin
import java.util.*;
class Solution {
    public int[][] kClosest(int[][] points, int k) {
        // 按到原点距离平方排序后取前 k 个点
        Arrays.sort(points, (a, b) ->
            (a[0] * a[0] + a[1] * a[1]) - (b[0] * b[0] + b[1] * b[1]));
        return Arrays.copyOfRange(points, 0, k);
    }
}
