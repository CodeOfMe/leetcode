// 1177. Can Make Palindrome from Substring
impl Solution {
    // 前缀异或掩码，奇数个数 - 2*k <= 1 时可变成回文，与 Python 版一致
    pub fn can_make_pali_queries(s: String, queries: Vec<Vec<i32>>) -> Vec<bool> {
        let b = s.as_bytes();
        let n = b.len();
        let mut pref = vec![0u32; n + 1];
        for i in 0..n {
            pref[i + 1] = pref[i] ^ (1u32 << (b[i] - b'a'));
        }
        queries.iter().map(|q| {
            let (i, j, k) = (q[0] as usize, q[1] as usize, q[2]);
            let odd = (pref[i] ^ pref[j + 1]).count_ones() as i32;
            odd - k * 2 <= 1
        }).collect()
    }
}
