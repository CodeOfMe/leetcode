// 1261. Find Elements in a Contaminated Binary Tree
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// FindElements 存储还原后的所有节点值集合
type FindElements struct {
	nums map[int]bool
}

// 按 contaminated 规则还原：左子 = 2*real+1，右子 = 2*real+2
func Constructor(root *TreeNode) FindElements {
	fe := FindElements{nums: map[int]bool{}}
	var dfs func(*TreeNode, int)
	dfs = func(node *TreeNode, real int) {
		if node == nil {
			return
		}
		node.Val = real
		fe.nums[real] = true
		dfs(node.Left, real*2+1)
		dfs(node.Right, real*2+2)
	}
	dfs(root, 0)
	return fe
}

func (this *FindElements) Find(target int) bool {
	return this.nums[target]
}
