// 94. Binary Tree Inorder Traversal
// LeetCode Rust 常见的所有权风格：用 take 把子节点取出，节点本身压栈，避免引用生命期问题
impl Solution {
    pub fn inorder_traversal(root: Option<Box<TreeNode>>) -> Vec<i32> {
        let mut out = Vec::new();
        let mut st: Vec<Box<TreeNode>> = Vec::new();
        let mut cur = root;
        loop {
            while let Some(mut n) = cur {
                cur = n.left.take();
                st.push(n);
            }
            match st.pop() {
                Some(mut n) => {
                    out.push(n.val);
                    cur = n.right.take();
                }
                None => break,
            }
        }
        out
    }
}
