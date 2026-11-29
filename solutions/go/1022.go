// 1022. Sum of Root To Leaf Binary Numbers
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs: num=(num<<1)+val 累加路径二进制值；叶子返回该值，内部节点返回左右子之和，逐层 mod 1e9+7。
func dfs1022(r *TreeNode, num int) int {
    if r == nil {
        return 0
    }
    num = (num << 1) + r.Val
    var res int
    if r.Left != nil || r.Right != nil {
        res = dfs1022(r.Left, num) + dfs1022(r.Right, num)
    } else {
        res = num
    }
    return res % (1e9 + 7)
}

func sumRootToLeaf(root *TreeNode) int {
    return dfs1022(root, 0)
}
