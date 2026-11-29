// 624. Maximum Distance in Arrays
import java.util.*;
class Solution {
    public int maxDistance(List<List<Integer>> arrays) {
        // 首先按照每个数组的第一个元素进行排序
        arrays.sort((a, b) -> a.get(0) - b.get(0));
        // 计算以第一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
        int d1 = Integer.MIN_VALUE;
        for (int i = 1; i < arrays.size(); i++)
            d1 = Math.max(d1, arrays.get(i).get(arrays.get(i).size() - 1));
        d1 -= arrays.get(0).get(0);

        // 再次对数组进行排序，这次按照每个数组的最后一个元素进行排序
        arrays.sort((a, b) -> a.get(a.size() - 1) - b.get(b.size() - 1));
        // 计算以最后一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
        int minFirst = Integer.MAX_VALUE;
        for (int i = 0; i + 1 < arrays.size(); i++)
            minFirst = Math.min(minFirst, arrays.get(i).get(0));
        int d2 = arrays.get(arrays.size() - 1).get(arrays.get(arrays.size() - 1).size() - 1) - minFirst;

        // 返回两个最大距离中的较大值
        return Math.max(d1, d2);
    }
}
