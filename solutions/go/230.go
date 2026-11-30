// 230. Kth Smallest Element in a BST
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// kthCounter 记录当前计数与结果，对应 Python 里 self.k / self.res
type kthCounter struct {
    k   int
    res int
}

// 中序遍历，计数器计到第 k 个时记录结果
func (c *kthCounter) dfs(root *TreeNode, k int) {
    if root == nil {
        return
    }
    if c.k < k && root.Left != nil {
        c.dfs(root.Left, k)
    }
    c.k++
    if c.k == k {
        c.res = root.Val
    }
    if c.k < k && root.Right != nil {
        c.dfs(root.Right, k)
    }
}

func kthSmallest(root *TreeNode, k int) int {
    c := &kthCounter{}
    c.dfs(root, k)
    return c.res
}
