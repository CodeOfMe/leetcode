// 480. Sliding Window Median
impl Solution {
    // 维护有序窗口：先排序初始窗口，每次移除最左元素 a 并插入新元素 b，
    // 中位数取 window[k/2] 与 window[k-k/2-1] 的平均（对应 Python 的 window[~(k//2)]）
    pub fn median_sliding_window(nums: Vec<i32>, k: i32) -> Vec<f64> {
        let k = k as usize;
        let mut window: Vec<i32> = nums[..k].to_vec();
        window.sort_unstable();
        let mut medians: Vec<f64> = Vec::new();
        let mut idx = 0usize;
        while idx + k - 1 < nums.len() {
            let a = nums[idx];
            let b = nums[idx + k - 1];
            let mid1 = k / 2;
            let mid2 = k - k / 2 - 1;
            medians.push(((window[mid1] as f64) + (window[mid2] as f64)) / 2.0);
            // 移除最左元素 a（remove 删除第一个匹配）
            let pos = window.partition_point(|&x| x < a);
            window.remove(pos);
            // 插入 b 并保持有序（bisect.insort）
            let p = window.partition_point(|&x| x < b);
            window.insert(p, b);
            idx += 1;
        }
        medians
    }
}
