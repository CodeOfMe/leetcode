// 97. Interleaving String
impl Solution {
    // 记忆化搜索，判断 s1[i..] 与 s2[j..] 能否交错形成 s3[k..]（k = i + j）
    fn dfs(
        i: usize,
        j: usize,
        s1: &[u8],
        s2: &[u8],
        s3: &[u8],
        memo: &mut Vec<Vec<i8>>,
    ) -> bool {
        if memo[i][j] != -1 {
            return memo[i][j] == 1;
        }
        let k = i + j;
        let ok = k >= s3.len() // s3 的当前字符匹配结束情况
            || (i < s1.len() && s3[k] == s1[i] && Self::dfs(i + 1, j, s1, s2, s3, memo)) // 尝试从 s1 取字符
            || (j < s2.len() && s3[k] == s2[j] && Self::dfs(i, j + 1, s1, s2, s3, memo)); // 尝试从 s2 取字符
        memo[i][j] = if ok { 1 } else { 0 };
        ok
    }

    // 判断字符串 s1 和 s2 是否可以交错形成 s3
    pub fn is_interleave(s1: String, s2: String, s3: String) -> bool {
        let (b1, b2, b3) = (s1.as_bytes(), s2.as_bytes(), s3.as_bytes());
        let (l1, l2, l3) = (b1.len(), b2.len(), b3.len());

        if l3 != l1 + l2 {
            return false; // 初步验证 s3 的长度是否合理
        }

        // memo[i][j]：0 未计算，1 true，其余 false
        let mut memo = vec![vec![-1i8; l2 + 1]; l1 + 1];
        Self::dfs(0, 0, b1, b2, b3, &mut memo) // 从起点开始查找交错路径
    }
}
