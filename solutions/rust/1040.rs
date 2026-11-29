// 1040. Moving Stones Until Consecutive II
impl Solution {
    pub fn num_moves_stones_ii(mut a: Vec<i32>) -> Vec<i32> {
        a.sort_unstable();
        let n = a.len();
        // high 取两端留空与去端内部空位的较大者
        let high = ((a[n - 1] - a[0] + 1 - n as i32).max(a[n - 2] - a[1] + 1)) as usize;
        let mut low = n;
        let mut i = 0usize;
        // 滑动窗口求最少移动次数
        for j in 0..n {
            while a[j] - a[i] >= n as i32 {
                i += 1;
            }
            if j - i + 1 == n - 1 && a[j] - a[i] == (n - 2) as i32 {
                low = low.min(2);
            } else {
                low = low.min(n - (j - i + 1));
            }
        }
        vec![low as i32, high as i32]
    }
}
