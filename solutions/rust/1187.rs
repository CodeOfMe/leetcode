// 1187. Make Array Strictly Increasing
use std::collections::HashMap;

impl Solution {
    // 第一个 > key 的下标（bisect_right）
    fn bisect_right(a: &Vec<i32>, key: i32) -> usize {
        let (mut l, mut r) = (0usize, a.len());
        while l < r {
            let m = l + (r - l) / 2;
            if a[m] <= key {
                l = m + 1;
            } else {
                r = m;
            }
        }
        l
    }

    // DP：dp[key]=最小交换次数；arr2 排序后用二分查找替换值
    pub fn make_array_increasing(arr1: Vec<i32>, mut arr2: Vec<i32>) -> i32 {
        arr2.sort_unstable();
        let mut dp: HashMap<i32, i32> = HashMap::new();
        dp.insert(-1, 0); // 初始状态：上一元素 -1，0 次交换

        for &i in &arr1 {
            let mut tmp: HashMap<i32, i32> = HashMap::new();
            for (&key, &cost) in &dp {
                if i > key {
                    // 当前元素直接继承上一状态
                    let e = tmp.entry(i).or_insert(i32::MAX);
                    *e = (*e).min(cost);
                }
                // 用 arr2 中大于 key 的最小值替换当前元素
                let loc = Self::bisect_right(&arr2, key);
                if loc < arr2.len() {
                    let e = tmp.entry(arr2[loc]).or_insert(i32::MAX);
                    *e = (*e).min(cost + 1);
                }
            }
            dp = tmp;
        }

        if dp.is_empty() {
            return -1;
        }
        *dp.values().min().unwrap()
    }
}
