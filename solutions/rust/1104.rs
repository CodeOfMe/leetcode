// 1104. Path In Zigzag Labelled Binary Tree
impl Solution {
    pub fn path_in_zig_zag_tree(label: i32) -> Vec<i32> {
        let mut res = vec![label];
        let mut label = label as i64;
        // 自底向上：由当前标签推导父标签，直到根 1
        while label != 1 {
            let d = label.ilog2();
            let offset = (1i64 << (d + 1)) - label - 1;
            label = ((1i64 << d) + offset) / 2;
            res.insert(0, label as i32);
        }
        res
    }
}
