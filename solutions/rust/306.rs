// 306. Additive Number
impl Solution {
    // 枚举前两个数 (s1=num[:i], s2=num[i:j])，其余交给 DFS 校验加法序列。
    // 跳过前导零(长度>1 且以 '0' 开头)的情况，用 i64 存数值。
    fn sub2ll(num: &[u8], start: usize, len: usize) -> i64 {
        let mut v: i64 = 0;
        for k in 0..len {
            v = v * 10 + (num[start + k] - b'0') as i64;
        }
        v
    }

    fn numdigits(mut x: i64) -> usize {
        let mut d = 1;
        while x >= 10 {
            x /= 10;
            d += 1;
        }
        d
    }

    fn dfs(num: &[u8], n: usize, pre1: i64, pre2: i64, i: usize) -> bool {
        if i == n {
            return true;
        }
        let sm = pre1 + pre2;
        let l = Self::numdigits(sm);
        if n - i < l {
            return false;
        }
        let nw = Self::sub2ll(num, i, l);
        nw == sm && Self::dfs(num, n, pre2, nw, i + l)
    }

    pub fn is_additive_number(num: String) -> bool {
        let b = num.as_bytes();
        let n = b.len();
        for i in 1..=n.saturating_sub(1) {
            if i + 1 > n {
                break;
            }
            if b[0] == b'0' && i > 1 {
                break;
            }
            let p1 = Self::sub2ll(b, 0, i);
            for j in (i + 1)..n {
                if b[i] == b'0' && (j - i) > 1 {
                    break;
                }
                let p2 = Self::sub2ll(b, i, j - i);
                if Self::dfs(b, n, p1, p2, j) {
                    return true;
                }
            }
        }
        false
    }
}
