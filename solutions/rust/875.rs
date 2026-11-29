// 875. Koko Eating Bananas
impl Solution {
    // 二分查找最小吃香蕉速度
    pub fn min_eating_speed(mut piles: Vec<i32>, h: i32) -> i32 {
        piles.sort_unstable();
        let mut l = 1;
        let mut r = piles[piles.len() - 1];
        while l <= r {
            let mid = (l + r) / 2;
            // 当前速度下吃完所有香蕉需要的时间
            let mut hh: i64 = 0;
            for &p in &piles {
                hh += ((p + mid - 1) / mid) as i64;
            }
            if hh > h as i64 {
                l = mid + 1; // 时间超过 H，需要更快
            } else if hh < h as i64 {
                r = mid - 1; // 时间少于 H，可以慢一些
            } else {
                return mid; // 恰好等于 H，直接返回
            }
        }
        l
    }
}
