// 1233. Remove Sub-Folders from the Filesystem
use std::collections::HashSet;

impl Solution {
    pub fn remove_subfolders(folder: Vec<String>) -> Vec<String> {
        // 用集合存储所有文件夹，便于查找父路径
        let st: HashSet<String> = folder.iter().cloned().collect();
        let mut removed: HashSet<String> = HashSet::new();

        // 遍历每个文件夹，检查其某个父路径是否也在集合中
        for f in &folder {
            let bytes = f.as_bytes();
            let mut is_removed = false;
            for i in 0..bytes.len() {
                if bytes[i] != b'/' { continue; }
                if i == 0 { continue; } // 空前缀跳过
                if st.contains(&f[..i]) { is_removed = true; break; }
            }
            if is_removed { removed.insert(f.clone()); }
        }

        // 返回最终不包含子文件夹的文件夹列表
        st.into_iter().filter(|f| !removed.contains(f)).collect()
    }
}
