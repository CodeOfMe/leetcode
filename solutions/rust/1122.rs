// 1122. Relative Sort Array
use std::collections::HashMap;

impl Solution {
    pub fn relative_sort_array(arr1: Vec<i32>, arr2: Vec<i32>) -> Vec<i32> {
        // arr2 中元素 -> 其索引位置
        let rank: HashMap<i32, usize> =
            arr2.iter().copied().enumerate().map(|(i, x)| (x, i)).collect();
        let m = arr2.len();

        let mut arr1 = arr1;
        // 在 arr2 中的按索引排；不在的排在末尾按自身值升序
        arr1.sort_unstable_by_key(|&x| match rank.get(&x) {
            Some(&p) => p,
            None => m + x as usize,
        });
        arr1
    }
}
