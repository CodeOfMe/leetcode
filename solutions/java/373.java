// 373. Find K Pairs with Smallest Sums
import java.util.*;
class Solution {
    // 最小堆存 int[]{sum, i, j}。先把 nums1[i] 配 nums2[0] 入堆，
    // 每次弹最小再推 (i, j+1)，取满 k 对。
    public List<List<Integer>> kSmallestPairs(int[] nums1, int[] nums2, int k) {
        List<List<Integer>> res = new ArrayList<>();
        if (nums1.length == 0 || nums2.length == 0 || k <= 0) return res;
        int n = nums2.length;
        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        for (int i = 0; i < nums1.length; i++)
            heap.offer(new int[]{nums1[i] + nums2[0], i, 0});
        int cnt = 0;
        while (!heap.isEmpty() && cnt < k) {
            int[] top = heap.poll();
            int i = top[1], j = top[2];
            cnt++;
            List<Integer> pair = new ArrayList<>();
            pair.add(nums1[i]); pair.add(nums2[j]);
            res.add(pair);
            if (j + 1 < n)
                heap.offer(new int[]{nums1[i] + nums2[j + 1], i, j + 1});
        }
        return res;
    }
}
