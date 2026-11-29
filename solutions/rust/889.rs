// 889. Construct Binary Tree from Preorder and Postorder Traversal
fn node(v: i32) -> Option<Box<TreeNode>> {
    Some(Box::new(TreeNode { val: v, left: None, right: None }))
}

// 用前序区间 [pl,ph) 与后序区间 [ol,oh) 还原子树
fn build889(pre: &[i32], post: &[i32], pl: usize, ph: usize, ol: usize, oh: usize) -> Option<Box<TreeNode>> {
    if pl >= ph {
        return None; // pre 为空
    }
    let mut root = Box::new(TreeNode { val: pre[pl], left: None, right: None }); // pre.pop(0) 作根
    let p = pl + 1; // 新的前序头
    let q = oh - 1; // post.pop() 移除根对应的尾
    if p < ph { // pre 仍非空
        if pre[p] == post[q - 1] { // 左子树前序首 == 后序尾，整段归左
            root.left = build889(pre, post, p, ph, ol, q);
        } else {
            let mut l = ol; while post[l] != pre[p] { l += 1; }        // post.index(pre[0])
            let mut r = p;  while pre[r] != post[q - 1] { r += 1; }    // pre.index(post[-1])
            root.left = build889(pre, post, p, r, ol, l + 1);
            root.right = build889(pre, post, r, ph, l + 1, q);
        }
    }
    Some(root)
}

impl Solution {
    pub fn construct_from_pre_post(pre: Vec<i32>, post: Vec<i32>) -> Option<Box<TreeNode>> {
        build889(&pre, &post, 0, pre.len(), 0, post.len())
    }
}
