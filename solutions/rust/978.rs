// 978. Longest Turbulent Subarray
impl Solution {
    // 先用相邻比较得到趋势数组 arr（true 升序），再统计趋势交替的最长子数组
    pub fn max_turbulence_size(a: Vec<i32>) -> i32 {
        let n = a.len();
        if n == 0 {
            return 0;
        }
        // arr[i] 表示 a[i] < a[i+1]
        let arr: Vec<bool> = (1..n).map(|i| a[i - 1] < a[i]).collect();

        // 长度不足 2 时结果是 n，否则初始为 2（与 Python 的 1 + (len>1) 对齐）
        let mut cur = 1 + (n > 1) as i32;
        let mut mx = cur;
        for i in 1..arr.len() {
            // 相邻元素不等且趋势发生翻转，湍流长度 +1
            if a[i] != a[i + 1] && arr[i] != arr[i - 1] {
                cur += 1;
                mx = mx.max(cur);
            } else {
                cur = 2;
            }
        }
        mx
    }
}
