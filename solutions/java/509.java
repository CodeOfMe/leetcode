// 509. Fibonacci Number
class Solution {
    // 递归计算斐波那契数列第 N 项：N>1 时为 fib(N-1)+fib(N-2)，否则直接返回 N。
    public int fib(int n) {
        return n > 1 ? fib(n - 1) + fib(n - 2) : n;
    }
}
