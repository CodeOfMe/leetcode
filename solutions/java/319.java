// 319. Bulb Switcher
class Solution {
    // 亮着的灯数等于 1..n 中完全平方数的个数，即 floor(sqrt(n))
    public int bulbSwitch(int n) {
        int r = (int) Math.sqrt(n);
        // 修正浮点误差，保证 r 是不超过 n 的最大整数平方根
        while ((long) (r + 1) * (r + 1) <= n) r++;
        while ((long) r * r > n) r--;
        return r;
    }
}
