// 202. Happy Number
class Solution {
    // 计算每个字符（数位）的平方和
    private int digitSquareSum(int n) {
        int s = 0;
        while (n > 0) {
            int d = n % 10;
            s += d * d;
            n /= 10;
        }
        return s;
    }

    public boolean isHappy(int n) {
        // 使用集合记录已经出现过的数字，避免重复计算
        java.util.Set<Integer> mem = new java.util.HashSet<>();
        while (n != 1) {
            n = digitSquareSum(n);
            if (mem.contains(n)) return false; // 出现过，进入循环
            mem.add(n);
        }
        return true;
    }
}
