// 572. Subtree of Another Tree
impl Solution {
    // 递归生成表示当前树结构的字符串，空节点用 "^" 表示
    fn traverse(node: &Option<Box<TreeNode>>, out: &mut String) {
        match node {
            None => out.push('^'),
            Some(n) => {
                out.push('$');
                out.push_str(&n.val.to_string());
                out.push('?');
                Self::traverse(&n.left, out);
                out.push('@');
                Self::traverse(&n.right, out);
            }
        }
    }

    // 判断 t 是否为 s 的子树：序列化成字符串后判断子串包含关系
    pub fn is_subtree(s: Option<Box<TreeNode>>, t: Option<Box<TreeNode>>) -> bool {
        let mut s_str = String::new();
        let mut t_str = String::new();
        Self::traverse(&s, &mut s_str);
        Self::traverse(&t, &mut t_str);
        s_str.contains(&t_str)
    }
}
