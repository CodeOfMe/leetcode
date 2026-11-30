// 971. Flip Binary Tree To Match Preorder Traversal
impl Solution {
    fn dfs(
        node: &mut Option<Box<TreeNode>>,
        voyage: &Vec<i32>,
        idx: &mut usize,
        res: &mut Vec<i32>,
    ) -> bool {
        let node = match node {
            Some(n) => n,
            None => return true,
        };
        if *idx >= voyage.len() || node.val != voyage[*idx] {
            return false;
        }
        *idx += 1;
        let need_flip = node.left.is_some()
            && (*idx >= voyage.len() || node.left.as_ref().unwrap().val != voyage[*idx]);
        if need_flip {
            std::mem::swap(&mut node.left, &mut node.right);
            res.push(node.val);
        }
        Self::dfs(&mut node.left, voyage, idx, res)
            && Self::dfs(&mut node.right, voyage, idx, res)
    }

    pub fn flip_match_voyage(
        mut root: Option<Box<TreeNode>>,
        voyage: Vec<i32>,
    ) -> Vec<i32> {
        let mut res: Vec<i32> = Vec::new();
        let mut idx: usize = 0;
        if Self::dfs(&mut root, &voyage, &mut idx, &mut res) {
            res
        } else {
            vec![-1]
        }
    }
}
