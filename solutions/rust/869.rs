// 869. Reordered Power of 2
impl Solution {
    // 统计一个非负整数的各位数字计数
    fn digit_count(x: i32) -> [i32; 10] {
        let mut cnt = [0i32; 10];
        let mut x = x;
        if x == 0 {
            cnt[0] = 1;
            return cnt;
        }
        while x > 0 {
            cnt[(x % 10) as usize] += 1;
            x /= 10;
        }
        cnt
    }

    // 判断 N 重排数字后能否成为 2 的幂：与某个 2^c (c<32) 的数字计数相同即可
    pub fn reordered_power_of2(n: i32) -> bool {
        let target = Self::digit_count(n);
        for c in 0..32 {
            if Self::digit_count(1i32 << c) == target {
                return true;
            }
        }
        false
    }
}
