// 1011. Capacity To Ship Packages Within D Days
class Solution {
    // 检查最大载重 mx 所需天数
    private int check(int[] weights, int mx) {
        int days = 1, cur = 0;
        for (int w : weights) {
            if (cur + w <= mx) {
                cur += w;
            } else {
                days += 1;
                cur = w;
            }
        }
        return days;
    }

    public int shipWithinDays(int[] weights, int D) {
        int mx = 0, sum = 0;
        for (int w : weights) {
            if (w > mx) mx = w;
            sum += w;
        }
        int l = mx, r = sum;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (check(weights, mid) <= D) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return r;
    }
}
