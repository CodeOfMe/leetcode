// 496. Next Greater Element I
use std::collections::HashMap;

impl Solution {
    pub fn next_greater_element(nums1: Vec<i32>, nums2: Vec<i32>) -> Vec<i32> {
        // 对 nums1 每个元素在 nums2 中定位后向右找第一个更大者，找不到记 -1。
        let mut pos: HashMap<i32, usize> = HashMap::new();
        for (i, &v) in nums2.iter().enumerate() {
            pos.insert(v, i);
        }
        let mut out: Vec<i32> = Vec::new();
        for &num in nums1.iter() {
            let mut val = -1;
            let p = pos[&num];
            for &x in nums2[p + 1..].iter() {
                if x > num {
                    val = x;
                    break;
                }
            }
            out.push(val);
        }
        out
    }
}
