// 1007. Minimum Domino Rotations For Equal Row
impl Solution {
    // 候选值只可能是 a[0] 或 b[0]。对候选 c：若每列满足 a[i]==c 或 b[i]==c，
    // 最小转动次数为 n - max(a 中 c 的个数, b 中 c 的个数)。取两候选最小，无解 -1。
    pub fn min_domino_rotations(a: Vec<i32>, b: Vec<i32>) -> i32 {
        let n = a.len();
        let mut best = n + 1;
        for &c in &[a[0], b[0]] {
            let mut count_a = 0;
            let mut count_b = 0;
            let mut ok = true;
            for i in 0..n {
                if a[i] != c && b[i] != c {
                    ok = false;
                    break;
                }
                if a[i] == c {
                    count_a += 1;
                }
                if b[i] == c {
                    count_b += 1;
                }
            }
            if ok {
                best = best.min(n - count_a.max(count_b));
            }
        }
        if best <= n {
            best as i32
        } else {
            -1
        }
    }
}
