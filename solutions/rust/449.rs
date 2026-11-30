// 449. Serialize and Deserialize BST
pub struct Codec;

impl Codec {
    pub fn new() -> Self {
        Codec
    }

    // 前序遍历序列化，空格分隔；BST 的前序序列可唯一重建。
    fn ser(r: &Option<Box<TreeNode>>, s: &mut String) {
        if let Some(node) = r {
            s.push_str(&node.val.to_string());
            s.push(' ');
            Self::ser(&node.left, s);
            Self::ser(&node.right, s);
        }
    }

    pub fn serialize(&self, root: Option<Box<TreeNode>>) -> String {
        let mut s = String::new();
        Self::ser(&root, &mut s);
        s
    }

    // 按前序重建，每个节点值需不超过上界 upper
    fn build(a: &[i32], i: &mut usize, upper: i64) -> Option<Box<TreeNode>> {
        if *i >= a.len() || a[*i] as i64 > upper {
            return None;
        }
        let v = a[*i];
        *i += 1;
        Some(Box::new(TreeNode {
            val: v,
            left: Self::build(a, i, v as i64),
            right: Self::build(a, i, upper),
        }))
    }

    pub fn deserialize(&mut self, data: String) -> Option<Box<TreeNode>> {
        let a: Vec<i32> = data
            .split_whitespace()
            .filter_map(|t| t.parse::<i32>().ok())
            .collect();
        let mut i = 0;
        Self::build(&a, &mut i, i64::MAX)
    }
}
