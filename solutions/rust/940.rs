// 940. Distinct Subsequences II
impl Solution {
    pub fn distinct_subseq_ii(s: String) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut res: i64 = 0;
        let mut end: [i64; 26] = [0; 26];   // 记录每个字符上次出现时的结果
        for c in s.bytes() {
            let idx = (c - b'a') as usize;
            let mut new_res = (res * 2 + 1 - end[idx]) % MOD;
            if new_res < 0 {
                new_res += MOD;   // 对齐 Python 的非负取模
            }
            let new_end = res + 1;
            res = new_res;
            end[idx] = new_end;
        }
        (res % MOD) as i32
    }
}
