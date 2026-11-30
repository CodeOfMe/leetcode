// 331. Verify Preorder Serialization of a Binary Tree
impl Solution {
    // 判断前序序列化（逗号分隔，'#' 表示空节点）能否构成有效二叉树
    pub fn is_valid_serialization(preorder: String) -> bool {
        let mut stack: Vec<String> = Vec::new();

        for tok in preorder.split(',') {
            // 将当前 token 压入栈中
            stack.push(tok.to_string());

            // 当栈顶两个元素都是 '#' 时，凑成一个完整子树，进行归约
            while stack.len() > 1
                && stack[stack.len() - 1] == "#"
                && stack[stack.len() - 2] == "#"
            {
                stack.pop(); // 弹出栈顶的两个 '#'
                stack.pop();

                // 如果此时栈为空，则当前序列无法构成有效二叉树
                if stack.is_empty() {
                    return false;
                }

                stack.pop(); // 弹出父节点
                stack.push("#".to_string()); // 压入 '#' 表示该节点的子树已处理完
            }
        }

        // 最终栈只应剩下一个 '#'，说明可构成有效二叉树
        stack.len() == 1 && stack[0] == "#"
    }
}
