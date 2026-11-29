// 410. Split Largest Sum of an Array
impl Solution {
    // 验证在最大子数组和不超过 mid 的前提下，分割数是否小于 m
    fn valid(mid: i64, nums: &Vec<i32>, m: i32) -> bool {
        let mut cnt: i64 = 0;
        let mut sm: i64 = 0;
        for &num in nums {
            sm += num as i64;
            if sm > mid {
                cnt += 1;
                if cnt >= m as i64 {
                    return false;
                }
                sm = num as i64;
            }
        }
        true
    }

    // 二分查找最小的最大子数组和
    pub fn split_array(nums: Vec<i32>, m: i32) -> i32 {
        let mut mx: i64 = 0;
        let mut sum: i64 = 0;
        for &x in &nums {
            mx = mx.max(x as i64);
            sum += x as i64;
        }
        let mut l = mx;
        let mut h = sum;
        while l < h {
            let mid = (l + h) / 2;
            if Self::valid(mid, &nums, m) {
                h = mid;
            } else {
                l = mid + 1;
            }
        }
        l as i32
    }
}
