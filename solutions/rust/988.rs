// 988. Smallest String Starting From Leaf
impl Solution {
    // 前插当前节点字符并递归；到达叶子时取字典序较小者
    fn dfs(node: &Option<Box<TreeNode>>, s: String, res: &mut String) {
        let n = node.as_ref().unwrap();
        let mut s = s;
        let mut pre = String::new();
        pre.push((b'a' + n.val as u8) as char);
        pre.push_str(&s);
        s = pre;
        if n.left.is_none() && n.right.is_none() {
            if res.is_empty() || s.as_str() < res.as_str() {
                *res = s;
            }
        } else {
            if n.left.is_some() {
                Self::dfs(&n.left, s.clone(), res);
            }
            if n.right.is_some() {
                Self::dfs(&n.right, s, res);
            }
        }
    }

    pub fn smallest_from_leaf(root: Option<Box<TreeNode>>) -> String {
        let mut res = String::new();
        Self::dfs(&root, String::new(), &mut res);
        res
    }
}
