// 842. Split Array into Fibonacci Sequence
impl Solution {
    // getStarter: 枚举前两个数 s1=S[:i], s2=S[i:j]，返回 (a, b, 下一待匹配位置)
    fn get_starter(s: &str) -> Vec<(i64, i64, usize)> {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut arr: Vec<(i64, i64, usize)> = Vec::new();
        for i in 1..=n.saturating_sub(1) {
            if i + 1 > n {
                break;
            }
            for j in (i + 1)..=n.saturating_sub(1) {
                if j > n {
                    break;
                }
                let s1 = &s[..i];
                let s2 = &s[i..j];
                // 跳过带前导零的多位数
                if (s1.as_bytes()[0] == b'0' && s1.len() > 1)
                    || (s2.as_bytes()[0] == b'0' && s2.len() > 1)
                {
                    continue;
                }
                let v1: i64 = s1.parse().unwrap();
                let v2: i64 = s2.parse().unwrap();
                arr.push((v1, v2, j));
            }
        }
        arr
    }

    // dfs: arr 已确定，i 为下一待匹配位置；找到完整拆分时写入 best 并返回 true
    fn dfs(s: &str, arr: &mut Vec<i64>, i: usize, mx: i64, best: &mut Vec<i64>) -> bool {
        let n = s.len();
        if i == n {
            // 整个串被完整匹配
            best.clear();
            best.extend_from_slice(arr);
            return true;
        }
        let sm = arr[arr.len() - 2] + arr[arr.len() - 1];
        let l = sm.to_string().len();
        if i + l > n {
            return false;
        }
        let nw: i64 = s[i..i + l].parse().unwrap();
        // 新数须等于前两数之和、且不超过 mx
        if nw == sm && 0 <= sm && sm < mx {
            arr.push(nw);
            if Self::dfs(s, arr, i + l, mx, best) {
                return true;
            }
            arr.pop();
        }
        false
    }

    pub fn split_into_fibonacci(s: String) -> Vec<i32> {
        let mx: i64 = 2_147_483_647; // 2**31 - 1
        let q = Self::get_starter(&s);
        for (p1, p2, i) in q {
            let mut arr = vec![p1, p2];
            let mut best: Vec<i64> = Vec::new();
            if Self::dfs(&s, &mut arr, i, mx, &mut best) {
                return best.into_iter().map(|x| x as i32).collect();
            }
        }
        Vec::new()
    }
}
