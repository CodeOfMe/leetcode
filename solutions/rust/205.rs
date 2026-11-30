// 205. Isomorphic Strings
impl Solution {
    // 判断两个字符串是否同构（双向一一对应）
    pub fn is_isomorphic(s: String, t: String) -> bool {
        let sb = s.as_bytes();
        let tb = t.as_bytes();
        // 判断两个字符串长度是否相等
        if sb.len() != tb.len() {
            return false;
        }

        // 用两张映射表对应 Python 的字典 dic 与其 values
        let mut s2t = [-1i32; 256];
        let mut t2s = [-1i32; 256];

        for i in 0..sb.len() {
            let a = sb[i] as usize;
            let b = tb[i] as usize;
            if s2t[a] == -1 && t2s[b] == -1 {
                // 当前字符没有映射且目标字符未被使用，建立对应关系
                s2t[a] = b as i32;
                t2s[b] = a as i32;
            } else if s2t[a] != b as i32 {
                // 已有映射但不匹配，返回 false
                return false;
            }
        }

        true // 完成遍历，返回 true
    }
}
