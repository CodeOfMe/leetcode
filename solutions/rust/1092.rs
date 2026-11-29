// 1092. Shortest Common Supersequence
impl Solution {
    // 计算两个字符串的最长公共子序列(LCS)。用长度 DP + 回溯重建，
    // 保持与 Python 相同的算法与并列取舍（字符不同时取较长者，等长时优先取 dp[i-1][j]）。
    fn compute_lcs(s: &[u8], t: &[u8]) -> Vec<u8> {
        let m = s.len();
        let n = t.len();
        let mut dp = vec![vec![0i32; n + 1]; m + 1];
        for i in 1..=m {
            for j in 1..=n {
                if s[i - 1] != t[j - 1] {
                    dp[i][j] = dp[i - 1][j].max(dp[i][j - 1]);
                } else {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                }
            }
        }

        // 回溯重建 LCS 字符串
        let mut lcs: Vec<u8> = Vec::new();
        let (mut i, mut j) = (m, n);
        while i > 0 && j > 0 {
            if s[i - 1] == t[j - 1] {
                lcs.push(s[i - 1]);
                i -= 1;
                j -= 1;
            } else if dp[i - 1][j] >= dp[i][j - 1] {
                i -= 1; // 等长时优先上移
            } else {
                j -= 1;
            }
        }
        lcs.reverse();
        lcs
    }

    // 返回 str1 与 str2 的最短公共超序列
    pub fn shortest_common_supersequence(str1: String, str2: String) -> String {
        let a = str1.as_bytes();
        let b = str2.as_bytes();
        let lcs = Self::compute_lcs(a, b);
        let mut ans: Vec<u8> = Vec::new();
        let (mut i, mut j) = (0usize, 0usize);
        let (m, n) = (a.len(), b.len());

        // 遍历 LCS 中的每个字符 ch
        for &ch in lcs.iter() {
            while i < m && a[i] != ch {
                ans.push(a[i]);
                i += 1;
            }
            while j < n && b[j] != ch {
                ans.push(b[j]);
                j += 1;
            }
            // 添加当前字符 ch，并更新指针 i 和 j
            ans.push(ch);
            i += 1;
            j += 1;
        }
        // 追加剩余部分 str1[i:] 与 str2[j:]
        ans.extend_from_slice(&a[i..]);
        ans.extend_from_slice(&b[j..]);
        String::from_utf8(ans).unwrap()
    }
}
