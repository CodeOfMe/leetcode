// 1014. Best Sightseeing Pair
class Solution {
    public int maxScoreSightseeingPair(int[] A) {
        int pre = 0, mx = Integer.MIN_VALUE; // mx 对应 -inf
        for (int j = 0; j < A.length; j++) {
            int a = A[j];
            mx = Math.max(mx, pre + a - j);
            pre = Math.max(pre, a + j);
        }
        return mx;
    }
}
