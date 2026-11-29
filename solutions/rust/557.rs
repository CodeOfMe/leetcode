// 557. Reverse Words in a String III
impl Solution {
    // 按空格分词，逐词反转，空格位置保持不变
    pub fn reverse_words(s: String) -> String {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut out: Vec<u8> = Vec::new();
        let mut j = 0; // 当前单词起始位置
        for i in 0..n {
            if i == n - 1 {
                // 最后一个字符：处理剩余部分并反转
                for k in (j..=i).rev() {
                    out.push(bytes[k]);
                }
                return String::from_utf8(out).unwrap();
            }
            if bytes[i] == b' ' {
                // 遇到空格：反转当前单词，保留空格
                for k in (j..i).rev() {
                    out.push(bytes[k]);
                }
                out.push(b' ');
                j = i + 1;
            }
        }
        String::from_utf8(out).unwrap()
    }
}
