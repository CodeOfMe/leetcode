// 894. All Possible Full Binary Trees
package sol

// 单文件编译检查，故在此定义最小节点结构
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// constr894 生成结点数为 n 的所有满二叉树
func constr894(n int) []*TreeNode {
	res := []*TreeNode{}
	if n == 1 {
		res = append(res, &TreeNode{Val: 0}) // 单叶
		return res
	}
	for i := 1; i < n; i += 2 { // 左子树 i 个，右子树 n-i-1 个
		ls := constr894(i)
		rs := constr894(n - i - 1)
		for _, l := range ls {
			for _, r := range rs {
				m := &TreeNode{Val: 0, Left: l, Right: r} // 各树共享子节点引用
				res = append(res, m)
			}
		}
	}
	return res
}

func allPossibleFBT(n int) []*TreeNode {
	return constr894(n)
}
