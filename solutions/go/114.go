// 114. Flatten Binary Tree to Linked List
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// traverse 后序递归：把左子树移到右链，返回调整后该子树最右节点
func traverse(node *TreeNode) *TreeNode {
    if node == nil {
        return nil
    }
    left := traverse(node.Left)
    right := traverse(node.Right)
    if node.Left != nil {
        // 左子树移到右子树位置，断开左链
        node.Right = node.Left
        node.Left = nil
    }
    if right != nil {
        return right
    }
    if left != nil {
        return left
    }
    return node
}

// flatten 原地展开为右链
func flatten(root *TreeNode) {
    traverse(root)
}
