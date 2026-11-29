// 988. Smallest String Starting From Leaf
package sol

// TreeNode 二叉树节点
type TreeNode988 struct {
    Val   int
    Left  *TreeNode988
    Right *TreeNode988
}

func smallestFromLeaf988(root *TreeNode988) string {
    res := ""
    var dfs func(node *TreeNode988, s string)
    dfs = func(node *TreeNode988, s string) {
        // 前插当前节点字符
        s = string(rune(int('a')+node.Val)) + s
        if node.Left == nil && node.Right == nil {
            // 到达叶子：取字典序较小者
            if res == "" || s < res {
                res = s
            }
        } else {
            if node.Left != nil {
                dfs(node.Left, s)
            }
            if node.Right != nil {
                dfs(node.Right, s)
            }
        }
    }
    dfs(root, "")
    return res
}
