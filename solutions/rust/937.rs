// 937. Reorder Log Files
impl Solution {
    pub fn reorder_log_files(logs: Vec<String>) -> Vec<String> {
        let mut letter: Vec<String> = Vec::new();
        let mut digit: Vec<String> = Vec::new();
        for l in &logs {
            let sp = l.find(' ').unwrap();
            let c = l.as_bytes()[sp + 1];
            if c.is_ascii_alphabetic() {
                letter.push(l.clone());
            } else {
                digit.push(l.clone());
            }
        }
        // 按 (空格后的内容, 标识符) 排序，对应 Python 的 key=(x[sp:], x[:sp])
        letter.sort_by(|x, y| {
            let sx = x.find(' ').unwrap();
            let sy = y.find(' ').unwrap();
            let kx = &x[sx..];
            let ky = &y[sy..];
            if kx != ky {
                kx.cmp(ky)
            } else {
                x[..sx].cmp(&y[..sy])
            }
        });
        letter.extend(digit);
        letter
    }
}
