// 919. Complete Binary Tree Inserter

// 完全二叉树的层序数组表示：每个节点记录 val 与左/右孩子下标
// 节点 i 的孩子位于 2i+1（左）与 2i+2（右），与 LeetCode 完全二叉树插入约定一致
struct CBTInserter {
    nodes: Vec<(i32, Option<usize>, Option<usize>)>,
}

impl CBTInserter {
    fn new(root: Option<Box<TreeNode>>) -> Self {
        let mut c = CBTInserter { nodes: Vec::new() };
        let root = root.unwrap();
        // 广度优先收集已有节点，构建自底向上的完全二叉树表示
        let mut q: Vec<&TreeNode> = vec![&root];
        let mut head = 0;
        while head < q.len() {
            let node = q[head];
            let idx = c.nodes.len();
            c.nodes.push((node.val, None, None));
            if let Some(lc) = &node.left {
                let li = c.nodes.len();
                c.nodes[idx].1 = Some(li);
                q.push(lc);
            }
            if let Some(rc) = &node.right {
                let ri = c.nodes.len();
                c.nodes[idx].2 = Some(ri);
                q.push(rc);
            }
            head += 1;
        }
        c
    }

    // 插入节点，返回插入节点的父节点值
    fn insert(&mut self, v: i32) -> i32 {
        let len = self.nodes.len();
        let parent = (len - 1) / 2;
        let child = len;
        self.nodes.push((v, None, None));
        if len % 2 == 0 {
            self.nodes[parent].2 = Some(child); // 偶数填右孩子
        } else {
            self.nodes[parent].1 = Some(child); // 否则填左孩子
        }
        self.nodes[parent].0
    }

    // 重建并返回根节点树
    fn get_root(&self) -> Option<Box<TreeNode>> {
        Self::build(&self.nodes, 0)
    }

    fn build(nodes: &[(i32, Option<usize>, Option<usize>)], i: usize) -> Option<Box<TreeNode>> {
        if i >= nodes.len() {
            return None;
        }
        let (val, l, r) = nodes[i];
        let mut t = TreeNode { val, left: None, right: None };
        if let Some(li) = l { t.left = Self::build(nodes, li); }
        if let Some(ri) = r { t.right = Self::build(nodes, ri); }
        Some(Box::new(t))
    }
}
