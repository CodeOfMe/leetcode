// 1233. Remove Sub-Folders from the Filesystem
use std::collections::HashSet;

impl Solution {
    pub fn remove_subfolders(folder: Vec<String>) -> Vec<String> {
        // 使用集合存储所有文件夹，以提高查找效率
        let mut st: HashSet<String> = folder.iter().cloned().collect();

        // 遍历每个文件夹，检查其某个父路径是否也在集合中
        for f in &folder {
            let bytes = f.as_bytes();
            let mut removed = false;
            for i in 0..bytes.len() {
                if bytes[i] != b'/' { continue; }
                if i == 0 { continue; } // 空前缀跳过；整体 p != f 由边界自然排除
                if st.contains(&f[..i]) { removed = true; break; }
            }
            if removed { st.remove(f); } // st.discard(f)
        }

        // 返回最终的不包含子文件夹的文件夹列表
        st.into_iter().collect()
    }
}
