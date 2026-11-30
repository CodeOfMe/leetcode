// 93. Restore IP Addresses
impl Solution {
    // 恢复给定字符串为有效的 IP 地址，返回所有可能的有效 IP 地址
    pub fn restore_ip_addresses(s: String) -> Vec<String> {
        if s.len() > 12 {
            return vec![];
        }

        // 初始状态，当前位置为 0，路径为空字符串；状态为 (cur, st)
        let mut bfs: Vec<(i32, String)> = vec![(0, String::new())];

        for ch in s.bytes() {
            let c = (ch - b'0') as i32;
            let mut new_bfs: Vec<(i32, String)> = Vec::new();
            for (cur, st) in &bfs {
                // 不加点：当前段数值加新字符后 <=255，且不以多余的 0 开头
                if cur * 10 + c <= 255 && !(st.ends_with('0') && *cur == 0) {
                    new_bfs.push((cur * 10 + c, format!("{}{}", st, c)));
                }
                // 加点：路径已非空，开启新的一段的
                if !st.is_empty() {
                    new_bfs.push((c, format!("{}.{}", st, c)));
                }
            }
            bfs = new_bfs; // 更新队列状态
        }

        // 过滤出有效的 IP 地址（共 4 部分，即 3 个点）
        bfs.into_iter()
            .filter(|(_, st)| st.matches('.').count() == 3)
            .map(|(_, st)| st)
            .collect()
    }
}
