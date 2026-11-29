// 718. Maximum Length of Repeated Subarray
impl Solution {
    // 忠实还原 Python 的字符串匹配思路：A 用分隔符 X 包裹，逐步把 B 拼进 sub，
    // 若 sub 是 A 的子串则匹配长度加一，否则去掉最旧的一个元素。
    pub fn find_length(a: Vec<i32>, b: Vec<i32>) -> i32 {
        let mut sa = String::from("X");
        for &x in &a {
            sa.push_str(&x.to_string());
            sa.push('X');
        }

        let mut sub = String::from("X");
        let mut res = 0;
        for &x in &b {
            sub.push_str(&x.to_string());
            sub.push('X');
            if sa.contains(&sub) {
                res += 1;
            } else {
                // 去掉最旧的一个元素：从 sub[1:] 中第一个 X 处截取
                let pos = sub[1..].find('X').unwrap() + 1;
                sub = sub[pos..].to_string();
            }
        }
        res
    }
}
