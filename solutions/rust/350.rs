// 350. Intersection of three arrays (忠实移植 python3/350.py)
// Python 用 Counter 求三对多重集交集 (1&2)+(2&3)+(1&3) 拼接
use std::collections::HashMap;

impl Solution {
    // 计算 A 与 B 的多重集交集（每个元素出现 min(countA,countB) 次），追加到 out
    fn pairwise(a: &Vec<i32>, b: &Vec<i32>, out: &mut Vec<i32>) {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in a { *cnt.entry(x).or_insert(0) += 1; }
        for &x in b {
            if let Some(c) = cnt.get_mut(&x) {
                if *c > 0 { out.push(x); *c -= 1; }
            }
        }
    }

    pub fn intersect(nums1: Vec<i32>, nums2: Vec<i32>, nums3: Vec<i32>) -> Vec<i32> {
        let mut res = Vec::new();
        Solution::pairwise(&nums1, &nums2, &mut res);
        Solution::pairwise(&nums2, &nums3, &mut res);
        Solution::pairwise(&nums1, &nums3, &mut res);
        res
    }
}
