// 349. Intersection of Two Arrays
use std::collections::HashSet;

impl Solution {
    // 忠实还原 Python 里 list(set(nums1) & set(nums2))：转集合求交集再转回列表。
    pub fn intersection(nums1: Vec<i32>, nums2: Vec<i32>) -> Vec<i32> {
        let s1: HashSet<i32> = nums1.into_iter().collect();
        let inter: HashSet<i32> = nums2.into_iter().filter(|x| s1.contains(x)).collect();
        inter.into_iter().collect()
    }
}
