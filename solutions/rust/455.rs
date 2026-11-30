// 455. Assign Cookies
impl Solution {
    // 贪心：升序排序后，最小需求配最小可满足的饼干（等价于 Python 降序后从尾部 pop）
    pub fn find_content_children(mut g: Vec<i32>, mut s: Vec<i32>) -> i32 {
        g.sort_unstable();
        s.sort_unstable();
        let (mut i, mut j, mut res) = (0usize, 0usize, 0i32);
        while i < g.len() && j < s.len() {
            if g[i] <= s[j] {
                res += 1;
                i += 1;
                j += 1;
            } else {
                j += 1;
            }
        }
        res
    }
}
