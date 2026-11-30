// 907. Sum of Subarray Minimums
impl Solution {
    // 单调栈：对每个元素 cur，找出它作为最小值的子数组个数。
    // 前后加哨兵（取 i32::MIN，等价于 Python 的 -inf，因 A[i] >= 1）。
    // 当当前值小于栈顶时弹出栈顶 cur，其贡献为 A[cur] * (i - cur) * (cur - 新栈顶)。
    // 累加用 i64 防溢出，最后对 1e9+7 取模。
    pub fn sum_subarray_mins(a: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut ext: Vec<i32> = Vec::with_capacity(a.len() + 2);
        ext.push(i32::MIN);
        ext.extend(a.iter().copied());
        ext.push(i32::MIN);

        let mut res: i64 = 0;
        let mut stack: Vec<usize> = Vec::new();
        for i in 0..ext.len() {
            while !stack.is_empty() && ext[*stack.last().unwrap()] > ext[i] {
                let cur = stack.pop().unwrap();
                let prev = *stack.last().unwrap();
                res += ext[cur] as i64 * (i - cur) as i64 * (cur - prev) as i64;
            }
            stack.push(i);
        }
        (res % MOD) as i32
    }
}
