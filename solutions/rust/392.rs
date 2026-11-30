// 392. Is Subsequence
impl Solution {
    // 判断字符串 s 是否是字符串 t 的子序列
    pub fn is_subsequence(s: String, t: String) -> bool {
        let t: Vec<char> = t.chars().collect();
        let mut index: isize = -1; // 记录当前字符在 t 中的索引位置
        for c in s.chars() {
            // 在 t 中从 index+1 的位置开始寻找 c，若找到则更新 index
            let mut found: isize = -1;
            let start = (index + 1) as usize;
            for j in start..t.len() {
                if t[j] == c {
                    found = j as isize;
                    break;
                }
            }
            if found == -1 {
                return false; // 若未找到，则返回 false
            }
            index = found;
        }
        // 如果 s 的所有字符都在 t 中按顺序出现过，则返回 true
        true
    }
}
