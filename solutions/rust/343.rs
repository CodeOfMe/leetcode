// 343. Integer Break
impl Solution {
    // 整数分割：把 n 拆成至少两个正整数之和，求最大乘积
    pub fn integer_break(n: i32) -> i32 {
        // pre 存储 n 小于 7 时的预计算结果
        let mut pre: Vec<i32> = vec![0, 1, 1, 2, 4, 6, 9];
        if n < 7 {
            return pre[n as usize]; // n < 7 直接返回预计算结果
        }

        // n >= 7 时动态规划递推
        for i in 7..=n as usize {
            let v = (pre[i - 2] * 2).max(pre[i - 3] * 3);
            pre.push(v);
        }
        *pre.last().unwrap()
    }
}
