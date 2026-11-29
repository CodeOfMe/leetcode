// 173. Binary Search Tree Iterator
// 用栈维护中序遍历：栈里始终保存一路向左的路径
struct BSTIterator {
    stk: Vec<Box<TreeNode>>,
}

// 将当前节点及其所有左子节点压栈
fn push_all(stk: &mut Vec<Box<TreeNode>>, node: Option<Box<TreeNode>>) {
    let mut cur = node;
    while let Some(mut n) = cur {
        let left = n.left.take();
        stk.push(n);
        cur = left;
    }
}

impl BSTIterator {
    fn new(root: Option<Box<TreeNode>>) -> Self {
        let mut stk = Vec::new();
        push_all(&mut stk, root);
        BSTIterator { stk }
    }

    // 弹出栈顶即为下一个最小值，再把它的右子树压栈
    fn next(&mut self) -> i32 {
        let mut n = self.stk.pop().unwrap();
        let right = n.right.take();
        push_all(&mut self.stk, right);
        n.val
    }

    fn has_next(&self) -> bool {
        !self.stk.is_empty()
    }
}
