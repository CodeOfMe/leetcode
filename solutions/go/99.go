// 99. Recover Binary Search Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// recoverTree 修复 BST 中被交换的两个节点（中序遍历找逆序对，原地交换值恢复正确排序）
func recoverTree(root *TreeNode) {
    var swap1, swap2, smaller *TreeNode

    // 中序遍历，找到被交换的两个节点
    var inorder func(node *TreeNode)
    inorder = func(node *TreeNode) {
        if node == nil {
            return
        }
        inorder(node.Left)

        // 中序序列里出现逆序对：前一个节点值大于当前节点值
        if smaller != nil && smaller.Val > node.Val {
            if swap1 == nil {
                swap1 = smaller // 第一个错误节点取首个逆序对前者
            }
            swap2 = node // 第二个错误节点取最后逆序对后者
        }
        smaller = node

        inorder(node.Right)
    }

    inorder(root)
    if swap1 != nil {
        swap1.Val, swap2.Val = swap2.Val, swap1.Val
    }
}
