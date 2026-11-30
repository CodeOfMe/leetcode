// 443. String Compression
// 忠实还原 Python：用 Vec<char> 模拟列表的 remove / insert / push。
// 遇到不同字符时把 count 的各位数字插入到位置 i；遇到相同字符则移除当前字符并累加 count；
// 末尾相同字符则移除后追加 count+1 的数字。最后写回 chars 并返回压缩后的长度。
impl Solution {
    pub fn compress(chars: &mut Vec<char>) -> i32 {
        let mut buf: Vec<char> = chars.clone();
        let mut curr = buf[0];
        let mut count: i32 = 1;
        let mut i: usize = 1;
        while i < buf.len() {
            if buf[i] != curr {
                curr = buf[i];
                if count > 1 {
                    let d: Vec<char> = count.to_string().chars().collect();
                    for (k, &c) in d.iter().enumerate() {
                        buf.insert(i + k, c); // 在位置 i 插入数字
                    }
                    i += d.len(); // 跳过已添加的计数字符
                }
            } else {
                if i == buf.len() - 1 {
                    buf.remove(i); // 移除最后一个相同字符
                    for c in (count + 1).to_string().chars() {
                        buf.push(c); // 追加数字
                    }
                    break;
                }
                buf.remove(i); // 移除当前字符
                count += 1;
            }
            i += 1;
        }
        let n = buf.len();
        *chars = buf;
        n as i32
    }
}
