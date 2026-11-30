// 845. Longest Mountain in Array
impl Solution {
    // 枚举山顶 i（比左右邻居都大），向两侧扩展找边界，更新最长山脉长度。
    pub fn longest_mountain(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut res = 0i32;
        if n < 3 {
            return 0;
        }
        for i in 1..n - 1 {
            if arr[i] > arr[i - 1] && arr[i] > arr[i + 1] {
                let mut l = i;
                let mut r = i;
                while l > 0 && arr[l] > arr[l - 1] {
                    // 向左找递增起点
                    l -= 1;
                }
                while r + 1 < n && arr[r] > arr[r + 1] {
                    // 向右找递减终点
                    r += 1;
                }
                res = res.max((r - l + 1) as i32);
            }
        }
        res
    }
}
