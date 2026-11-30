// 1004. Max Consecutive Ones III
impl Solution {
    pub fn longest_ones(a: Vec<i32>, k: i32) -> i32 {
        // 初始化零的位置列表，包括边界值 -1 和 len(A)
        let mut zeros: Vec<i32> = vec![-1];
        for (i, &c) in a.iter().enumerate() {
            if c == 0 {
                zeros.push(i as i32);
            }
        }
        zeros.push(a.len() as i32);

        let mut res = 0;
        // 遍历零的位置列表，找到最大连续 1 的长度
        let mut j = (k + 1) as usize;
        while j < zeros.len() {
            let v = zeros[j] - zeros[j - (k as usize) - 1] - 1;
            if v > res {
                res = v;
            }
            j += 1;
        }

        // 对应 Python 的 `res or K and len(A)`：res 非零取 res，否则 K 为 0 取 0，否则取 len(A)
        if res == 0 && k != 0 {
            res = a.len() as i32;
        }
        res
    }
}
