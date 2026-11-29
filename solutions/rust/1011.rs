// 1011. Capacity To Ship Packages Within D Days
impl Solution {
    // 检查最大载重 mx 所需天数
    fn check(weights: &Vec<i32>, mx: i32) -> i32 {
        let mut days = 1i32;
        let mut cur = 0i32;
        for &w in weights {
            if cur + w <= mx {
                cur += w;
            } else {
                days += 1;
                cur = w;
            }
        }
        days
    }

    pub fn ship_within_days(weights: Vec<i32>, d: i32) -> i32 {
        let mx = *weights.iter().max().unwrap();
        let sum: i32 = weights.iter().sum();
        let (mut l, mut r) = (mx, sum);
        while l < r {
            let mid = l + (r - l) / 2;
            if Self::check(&weights, mid) <= d {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        r
    }
}
