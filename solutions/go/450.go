// 450. Delete Node in a BST
package sol

// TreeNode 二叉树节点
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// deleteNode 二叉搜索树删除：命中后用右子树最小值替换并递归删除该最小节点
func deleteNode(root *TreeNode, key int) *TreeNode {
    if root == nil {
        return nil
    }
    if root.Val > key {
        root.Left = deleteNode(root.Left, key) // key 在左子树
    } else if root.Val < key {
        root.Right = deleteNode(root.Right, key) // key 在右子树
    } else {
        if root.Right == nil {
            return root.Left
        } else if root.Left == nil {
            return root.Right
        } else {
            tmp := root.Right
            mini := tmp.Val
            for tmp.Left != nil {
                tmp = tmp.Left
                mini = tmp.Val
            }
            root.Val = mini
            root.Right = deleteNode(root.Right, mini)
        }
    }
    return root
}
