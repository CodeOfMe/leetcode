// 524. Longest Word in Dictionary through Deleting
impl Solution {
    // 在字典 d 中找出能由 s 删除若干字符得到的最长单词；长度相同则取字典序最小。
    pub fn find_longest_word(s: String, mut d: Vec<String>) -> String {
        // 按 (长度降序, 字典序升序) 排序
        d.sort_by(|x, y| {
            if x.len() != y.len() {
                y.len().cmp(&x.len())
            } else {
                x.cmp(y)
            }
        });
        let sb = s.as_bytes();
        // 依次检查，第一个是 s 的子序列的即为答案
        for w in d.iter() {
            let wb = w.as_bytes();
            let mut i = 0usize;
            for &c in sb.iter() {
                if i < wb.len() && c == wb[i] {
                    i += 1;
                }
            }
            if i == wb.len() {
                return w.clone();
            }
        }
        String::new()
    }
}
