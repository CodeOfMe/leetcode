// 414. Third Maximum Number
impl Solution {
    // Python 版用 list(set(nums)) 去重，但集合遍历顺序不可复现；注释里把 s 描述为
    // 有序（末元素最大、倒数第三为第三大），故这里忠实实现为「去重 + 升序排序」。
    pub fn third_max(nums: Vec<i32>) -> i32 {
        let mut s = nums;
        s.sort_unstable();
        s.dedup(); // 升序唯一数组
        // 升序时末元素最大，Python 里的过滤分支不会触发，保留语义
        let n = s.len();
        if n >= 3 {
            s[n - 3]
        } else {
            s[n - 1]
        }
    }
}
