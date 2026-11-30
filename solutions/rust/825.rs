// 825. Friends Of Appropriate Ages
impl Solution {
    // 统计年龄频次，枚举两个年龄段 A、B。
    // 请求成立条件：B > 0.5*A + 7 且 B <= A（用整数 2*B > A+14 避免浮点）。
    // A==B 时贡献 cnt[A]*(cnt[A]-1)，否则 cnt[A]*cnt[B]。
    pub fn num_friend_requests(ages: Vec<i32>) -> i32 {
        let mut cnt = vec![0i32; 121];
        for &a in &ages {
            cnt[a as usize] += 1;
        }
        let mut res = 0i32;
        for a in 1..=120 {
            if cnt[a] == 0 {
                continue;
            }
            for b in 1..=120 {
                if cnt[b] == 0 {
                    continue;
                }
                if 2 * b <= a + 14 || b > a {
                    continue;
                }
                if a == b {
                    res += cnt[a] * (cnt[a] - 1);
                } else {
                    res += cnt[a] * cnt[b];
                }
            }
        }
        res
    }
}
