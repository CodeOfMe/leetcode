// 388. Longest Absolute File Path
use std::collections::HashMap;

impl Solution {
    // 按行处理，depth 为前导制表符数，pathlen[d] 记录深度 d 的路径长度
    pub fn length_longest_path(input: String) -> i32 {
        let mut maxlen = 0i32;
        let mut pathlen: HashMap<usize, i32> = HashMap::new();
        pathlen.insert(0, 0);
        for line in input.split('\n') {
            let trimmed = line.trim_start_matches('\t');
            let depth = line.len() - trimmed.len(); // 缩进程度
            if trimmed.contains('.') {
                // 文件
                let cand = pathlen.get(&depth).copied().unwrap_or(0) + trimmed.len() as i32;
                if cand > maxlen {
                    maxlen = cand;
                }
            } else {
                // 目录，+1 为斜杠
                pathlen.insert(depth + 1, pathlen.get(&depth).copied().unwrap_or(0) + trimmed.len() as i32 + 1);
            }
        }
        maxlen
    }
}
