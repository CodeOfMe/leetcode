// 606. Construct String from Binary Tree
impl Solution {
    // 将二叉树转换为字符串表示形式。
    // 忠实移植 Python 原解：右子树部分在原代码里带一个字面量 '.'。
    pub fn tree2str(t: Option<Box<TreeNode>>) -> String {
        match t {
            None => String::new(),
            Some(node) => {
                // 树节点的值
                let parent = node.val.to_string();

                // 左子树部分
                let left = if node.left.is_some() || node.right.is_some() {
                    format!("({})", Self::tree2str(node.left))
                } else {
                    String::new()
                };

                // 右子树部分（原 Python 里带一个字面量 '.'）
                let right = if node.right.is_some() {
                    format!("(.{})", Self::tree2str(node.right))
                } else {
                    String::new()
                };

                // 返回完整的字符串表示形式
                parent + &left + &right
            }
        }
    }
}
