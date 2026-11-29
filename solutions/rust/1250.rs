// 1250. Check If It Is a Good Array
impl Solution {
    // 求全数组 GCD；GCD 为 1 则存在整数组合使和为 1（贝祖定理）
    fn gcd(mut a: i32, mut b: i32) -> i32 {
        while b != 0 {
            let t = a % b;
            a = b;
            b = t;
        }
        a
    }

    pub fn is_good_array(nums: Vec<i32>) -> bool {
        let mut g = 0;
        for &x in &nums {
            g = Self::gcd(g, x);
        }
        g == 1
    }
}
