// 987. Vertical Order Traversal of a Binary Tree
impl Solution {
    // DFS 收集 (x, y, val)
    fn dfs(node: &Option<Box<TreeNode>>, x: i32, y: i32, arr: &mut Vec<(i32, i32, i32)>) {
        if let Some(n) = node {
            arr.push((x, y, n.val));
            Self::dfs(&n.left, x - 1, y + 1, arr);
            Self::dfs(&n.right, x + 1, y + 1, arr);
        }
    }

    pub fn vertical_traversal(root: Option<Box<TreeNode>>) -> Vec<Vec<i32>> {
        let mut arr: Vec<(i32, i32, i32)> = Vec::new();
        Self::dfs(&root, 0, 0, &mut arr);
        // 按 x，再 y，再 val 排序
        arr.sort_unstable();
        let mut res: Vec<Vec<i32>> = Vec::new();
        // 按 x 分组
        let mut i = 0usize;
        while i < arr.len() {
            let mut j = i;
            while j < arr.len() && arr[j].0 == arr[i].0 {
                j += 1;
            }
            let g: Vec<i32> = arr[i..j].iter().map(|t| t.2).collect();
            res.push(g);
            i = j;
        }
        res
    }
}
