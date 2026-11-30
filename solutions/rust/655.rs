// 655. Print Binary Tree
impl Solution {
    // 计算列数（宽度），Python 里命名为 height
    fn traverse(node: Option<&TreeNode>) -> usize {
        match node {
            None => 0,
            Some(n) => {
                let l = Self::traverse(n.left.as_deref());
                let r = Self::traverse(n.right.as_deref());
                l.max(r) * 2 + 1
            }
        }
    }

    // 栈按层推进，节点位置用 padding 折半推导。
    pub fn print_tree(root: Option<Box<TreeNode>>) -> Vec<Vec<String>> {
        let mut res: Vec<Vec<String>> = Vec::new();
        let root = match root {
            None => return res,
            Some(r) => r,
        };
        let width = Self::traverse(Some(root.as_ref()));
        // 栈元素：(节点引用, 列位置)，对应 Python 的 stack + dic
        let mut stack: Vec<(&TreeNode, usize)> = vec![(root.as_ref(), width / 2)];
        let mut padding = width / 2;
        while !stack.is_empty() {
            let mut out = vec![String::new(); width];
            let mut tmp: Vec<(&TreeNode, usize)> = Vec::new();
            padding /= 2;
            for (node, p) in &stack {
                out[*p] = node.val.to_string();
                if let Some(l) = node.left.as_ref() {
                    tmp.push((l.as_ref(), p - padding - 1));
                }
                if let Some(r) = node.right.as_ref() {
                    tmp.push((r.as_ref(), p + padding + 1));
                }
            }
            res.push(out);
            stack = tmp;
        }
        res
    }
}
