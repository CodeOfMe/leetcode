// 722. Remove Comments
// 忠实移植 Python 版：维护 block（是否在块注释中）、cont（当前行是否延续自块注释）、
// blockStart（块注释在当前行的开始列）。cache 跨行累积。
impl Solution {
    pub fn remove_comments(source: Vec<String>) -> Vec<String> {
        let mut res: Vec<String> = Vec::new();
        let mut block = false;
        let mut cont = false;
        let mut block_start: i64 = -1;
        let mut cache: String = String::new();

        for line in &source {
            if !cont {
                cache.clear();
            }
            let chars: Vec<char> = line.chars().collect();
            let n = chars.len();
            for i in 0..n {
                let c = chars[i];
                if !block {
                    cache.push(c);
                }
                // cache 末尾两个字符
                let clen = cache.chars().count();
                let last2: String = if clen >= 2 {
                    let cs: Vec<char> = cache.chars().collect();
                    cs[cs.len() - 2..].iter().collect()
                } else {
                    String::new()
                };

                if last2 == "//" {
                    cache.pop();
                    cache.pop();
                    break;
                } else if last2 == "/*" {
                    block_start = i as i64;
                    cache.pop();
                    cache.pop();
                    block = true;
                } else if i >= 1
                    && chars[i - 1] == '*'
                    && chars[i] == '/'
                    && block_start < (i as i64) - 1
                {
                    // 块注释结束
                    block = false;
                }
            }

            if !block {
                if !cache.is_empty() {
                    res.push(cache.clone());
                }
            } else {
                // 当前行仍在块注释中，保持 cache 与状态
                cont = true;
                block_start = -1;
            }
        }
        res
    }
}
