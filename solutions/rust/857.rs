// 857. Minimum Cost to Hire K Workers
use std::collections::BinaryHeap;

impl Solution {
    // 按工资/质量比值排序，维护大小为 K 的最大质量堆
    pub fn mincost_to_hire_workers(quality: Vec<i32>, wage: Vec<i32>, k: i32) -> f64 {
        let n = quality.len();
        // (ratio, q)，元组序即按 ratio 升序
        let mut workers: Vec<(f64, i32)> = (0..n)
            .map(|i| (wage[i] as f64 / quality[i] as f64, quality[i]))
            .collect();
        workers.sort_by(|a, b| a.0.partial_cmp(&b.0).unwrap());

        let mut heap: BinaryHeap<i32> = BinaryHeap::new();   // 最大堆保存质量
        let mut sumq: f64 = 0.0;
        let mut res: f64 = 1e18;   // 对应 float("inf")
        for &(ratio, q) in &workers {
            heap.push(q);
            sumq += q as f64;
            if heap.len() > k as usize {
                // 弹出质量最大的工人
                sumq -= heap.pop().unwrap() as f64;
            }
            if heap.len() == k as usize {
                // 恰好 K 人时更新最小成本
                res = res.min(ratio * sumq);
            }
        }
        res
    }
}
