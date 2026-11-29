// 68. Text Justification
impl Solution {
    pub fn full_justify(words: Vec<String>, max_width: i32) -> Vec<String> {
        // 贪心凑行；非末行两端对齐，末行左对齐
        let mw = max_width as usize;
        let mut res: Vec<String> = Vec::new();
        let mut used: usize = 0;
        let mut line: Vec<&str> = Vec::new();
        for idx in 0..words.len() {
            let w = words[idx].as_str();
            if line.is_empty() || w.len() + used + line.len() <= mw {
                used += w.len();
                line.push(w);
            } else {
                let mut buf = String::new();
                if line.len() == 1 {
                    buf.push_str(line[0]);
                    for _ in 0..(mw - used) {
                        buf.push(' ');
                    }
                } else {
                    let br = (mw - used) / (line.len() - 1);
                    let extra = (mw - used) % (line.len() - 1);
                    buf.push_str(line[0]);
                    for k in 1..line.len() {
                        let sp = br + if k - 1 < extra { 1 } else { 0 };
                        for _ in 0..sp {
                            buf.push(' ');
                        }
                        buf.push_str(line[k]);
                    }
                }
                res.push(buf);
                used = w.len();
                line.clear();
                line.push(w);
            }
        }
        // 最后一行左对齐
        let mut buf = String::new();
        for (k, w) in line.iter().enumerate() {
            if k > 0 {
                buf.push(' ');
            }
            buf.push_str(w);
        }
        while buf.len() < mw {
            buf.push(' ');
        }
        res.push(buf);
        res
    }
}
