// 654. Maximum Binary Tree
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// build 在 nums[lo:hi) 中取最大值为根，递归构造左右子树
func build(nums []int, lo, hi int) *TreeNode {
	if lo >= hi {
		return nil
	}
	pos := lo
	for i := lo; i < hi; i++ {
		if nums[i] > nums[pos] {
			pos = i
		}
	}
	root := &TreeNode{Val: nums[pos]}
	root.Left = build(nums, lo, pos)
	root.Right = build(nums, pos+1, hi)
	return root
}

// constructMaximumBinaryTree 以区间最大值为根递归构造最大二叉树
func constructMaximumBinaryTree(nums []int) *TreeNode {
	return build(nums, 0, len(nums))
}
