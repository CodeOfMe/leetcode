// 854. K-Similar Strings
impl Solution {
    // 深搜 + 剪枝：每次找第一个不匹配位置 i，尝试把满足条件的 s[j] 换到 i
    pub fn k_similarity(s1: String, s2: String) -> i32 {
        let n = s1.len();
        let b: Vec<u8> = s2.into_bytes();
        // 栈，初始 (i=0, cnt=0, s=s1)
        let mut stack: Vec<(usize, i32, Vec<u8>)> = Vec::new();
        stack.push((0, 0, s1.into_bytes()));

        let mut k = i32::MAX; // 对应 float("inf")
        while let Some((mut i, cnt, mut s)) = stack.pop() {
            // 找到与 b 当前位置字符不同的第一个位置 i
            while i < n && s[i] == b[i] {
                i += 1;
            }
            if i == n {
                if cnt < k {
                    k = cnt;
                }
            } else {
                // 寻找可交换位置 j：s[j] == b[i] 且 s[j] != b[j]
                for j in (i + 1)..n {
                    if s[j] == b[i] && s[j] != b[j] {
                        let mut ls = s.clone();
                        ls.swap(i, j);
                        stack.push((i + 1, cnt + 1, ls));
                    }
                }
            }
        }
        k
    }
}
