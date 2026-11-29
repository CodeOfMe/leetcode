// 978. Longest Turbulent Subarray
impl Solution {
    pub fn max_turbulence_size(a: Vec<i32>) -> i32 {
        let n = a.len();
        if n == 0 {
            return 0;
        }
        // 记录每对相邻元素是否成升序
        let arr: Vec<bool> = (1..n).map(|i| a[i - 1] < a[i]).collect();
        let mut cur = 1 + (n > 1) as i32;
        let mut mx = cur;
        for i in 1..arr.len() {
            if a[i] != a[i + 1] && arr[i] != arr[i - 1] {
                cur += 1;
                if cur > mx {
                    mx = cur;
                }
            } else {
                cur = 2;
            }
        }
        mx
    }
}
