// 297. Serialize and Deserialize Binary Tree
use std::collections::VecDeque;

// Codec：层序 BFS，与 Python 串格式一致（空节点写 "null#"，否则写 "val#"）。
// 内部用一个节点池(下标表示父子引用)来重建，避免 Box 自引用借用问题。
pub struct Codec;

struct PNode {
    val: i32,
    left: Option<usize>,
    right: Option<usize>,
}

impl Codec {
    pub fn new() -> Self {
        Codec
    }

    // 先把字符串 token 化为 Vec<Option<i32>>（None 表示 null）
    fn tokens(data: &str) -> Vec<Option<i32>> {
        data.split('#')
            .filter(|t| !t.is_empty())
            .map(|t| if t == "null" { None } else { t.parse::<i32>().ok() })
            .collect()
    }

    // 用一层下标数组把池里的节点连线，返回与池下标一一对应的最终 Box 树根。
    fn build(&self, toks: Vec<Option<i32>>) -> Option<Box<TreeNode>> {
        if toks.is_empty() || toks[0].is_none() {
            return None;
        }
        // 节点池：下标 -> PNode
        let mut pool: Vec<PNode> = Vec::new();
        pool.push(PNode { val: toks[0].unwrap(), left: None, right: None });
        let mut q: VecDeque<usize> = VecDeque::new();
        q.push_back(0);
        let mut p = 1;
        while let Some(idx) = q.pop_front() {
            // 取左右 token
            let l = toks.get(p).copied().flatten();
            let r = toks.get(p + 1).copied().flatten();
            p += 2;
            if let Some(v) = l {
                let j = pool.len();
                pool.push(PNode { val: v, left: None, right: None });
                pool[idx].left = Some(j);
                q.push_back(j);
            }
            if let Some(v) = r {
                let j = pool.len();
                pool.push(PNode { val: v, left: None, right: None });
                pool[idx].right = Some(j);
                q.push_back(j);
            }
        }
        // 递归把池转成 Box 树
        self.to_box(&pool, 0)
    }

    fn to_box(&self, pool: &Vec<PNode>, idx: usize) -> Option<Box<TreeNode>> {
        let pn = &pool[idx];
        Some(Box::new(TreeNode {
            val: pn.val,
            left: pn.left.map(|i| self.to_box(pool, i)).unwrap_or(None),
            right: pn.right.map(|i| self.to_box(pool, i)).unwrap_or(None),
        }))
    }

    pub fn serialize(&self, root: Option<Box<TreeNode>>) -> String {
        let mut s = String::new();
        if root.is_none() {
            return s;
        }
        let mut q: VecDeque<&Option<Box<TreeNode>>> = VecDeque::new();
        q.push_back(&root);
        while let Some(cur) = q.pop_front() {
            match cur.as_ref() {
                None => s.push_str("null#"),
                Some(node) => {
                    s.push_str(&node.val.to_string());
                    s.push('#');
                    q.push_back(&node.left);
                    q.push_back(&node.right);
                }
            }
        }
        s
    }

    pub fn deserialize(&self, data: String) -> Option<Box<TreeNode>> {
        if data.is_empty() {
            return None;
        }
        self.build(Self::tokens(&data))
    }
}
