// 932. Beautiful Array
impl Solution {
    // 递归构造：前半部分由 N-N//2 的美丽数组映射而来，偶数在前奇数在后
    pub fn beautiful_array(n: i32) -> Vec<i32> {
        if n == 1 {
            return vec![1];
        }
        let half = Self::beautiful_array(n - n / 2);
        let mut res: Vec<i32> = Vec::with_capacity(n as usize);
        // 偶数序列（不超过 N）
        for &i in &half {
            let v = i * 2;
            if v <= n {
                res.push(v);
            }
        }
        // 奇数序列
        for &i in &half {
            res.push(i * 2 - 1);
        }
        res
    }
}
