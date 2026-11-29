// 730. Count Different Palindromic Subsequences
use std::collections::HashMap;

impl Solution {
    pub fn count_palindromic_subsequences(s: String) -> i32 {
        let mod_val: i64 = 1_000_000_007;
        let bytes = s.as_bytes().to_vec();
        let mut memo: HashMap<(i32, i32), i64> = HashMap::new();
        let n = bytes.len() as i32;
        Self::dfs(&bytes, 0, n - 1, mod_val, &mut memo) as i32
    }

    fn dfs(
        s: &[u8],
        i: i32,
        j: i32,
        mod_val: i64,
        memo: &mut HashMap<(i32, i32), i64>,
    ) -> i64 {
        if let Some(&v) = memo.get(&(i, j)) {
            return v;
        }
        let mut cnt: i64 = 0;

        // 遍历 'a'~'d' 四个字符，找它们在 s[i..=j] 中第一次与最后一次出现的位置
        for x in b'a'..=b'd' {
            let mut l = -1i32;
            let mut r = -1i32;
            let mut k = i;
            while k <= j {
                if s[k as usize] == x {
                    if l == -1 {
                        l = k;
                    }
                    r = k;
                }
                k += 1;
            }
            if l == -1 {
                continue; // 没有该字符
            }

            if l != r {
                // 左右边界不同，存在内部子序列
                cnt += Self::dfs(s, l + 1, r - 1, mod_val, memo) + 2;
            } else {
                cnt += 1;
            }
        }

        let res = cnt % mod_val;
        memo.insert((i, j), res);
        res
    }
}
