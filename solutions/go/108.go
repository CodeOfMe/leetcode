// 108. Convert Sorted Array to Binary Search Tree
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 取中间索引为根（mid = len/2，向下取整），递归构建左右子树
func sortedArrayToBST(nums []int) *TreeNode {
    var build func(lo, hi int) *TreeNode
    build = func(lo, hi int) *TreeNode {
        if lo >= hi {
            return nil // 空区间返回 nil
        }
        mid := (lo + hi) / 2
        root := &TreeNode{Val: nums[mid]}
        root.Left = build(lo, mid)
        root.Right = build(mid+1, hi)
        return root
    }
    return build(0, len(nums))
}
