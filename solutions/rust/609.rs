// 609. Duplicate File in System
use std::collections::HashMap;

impl Solution {
    // 查找重复文件：用哈希表把相同内容的文件路径归到一起，返回长度>1的组。
    pub fn find_duplicate(paths: Vec<String>) -> Vec<Vec<String>> {
        let mut dic: HashMap<String, Vec<String>> = HashMap::new();   // content -> 完整路径列表
        for path in &paths {
            // 分割路径字符串：root 是根目录，其余是文件名(内容)
            let mut it = path.split(' ');
            let root = it.next().unwrap();
            for file in it {
                // 拆分文件名和内容： name(content)
                let paren = file.find('(').unwrap();
                let name = &file[..paren];
                let content = file[paren + 1..].trim_end_matches(')');   // 去除尾部 ')'
                dic.entry(content.to_string())
                    .or_insert_with(Vec::new)
                    .push(format!("{}/{}", root, name));
            }
        }
        // 返回所有重复文件列表
        dic.into_values().filter(|v| v.len() > 1).collect()
    }
}
