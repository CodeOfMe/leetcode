// 795. Number of Subarrays with Bounded Maximum
impl Solution {
    // res: 结果；start: 最近一个 >R 元素的位置；diff: 以当前 i 结尾的合法子数组数
    pub fn num_subarray_bounded_max(a: Vec<i32>, l: i32, r: i32) -> i32 {
        let mut res: i64 = 0;
        let mut start: i64 = -1;
        let mut diff: i64 = 0;
        for i in 0..a.len() {
            let i = i as i64;
            if l <= a[i as usize] && a[i as usize] <= r {
                // 当前元素在范围内：更新连续有效长度并累加结果
                diff = i - start;
                res += i - start;
            } else if a[i as usize] > r {
                // 超过上界：重置起始位置与计数器
                diff = 0;
                start = i;
            } else {
                // 低于下界：沿用当前的连续有效长度
                res += diff;
            }
        }
        res as i32
    }
}
