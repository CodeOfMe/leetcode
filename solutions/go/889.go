// 889. Construct Binary Tree from Preorder and Postorder Traversal
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// 用前序区间 [pl,ph) 与后序区间 [ol,oh) 还原子树
func buildTree889(pre, post []int, pl, ph, ol, oh int) *TreeNode {
	if pl >= ph {
		return nil // pre 为空
	}
	root := &TreeNode{Val: pre[pl]} // pre.pop(0) 作根
	p := pl + 1                     // 新的前序头
	q := oh - 1                     // post.pop() 移除根对应的尾
	if p < ph {                     // pre 仍非空
		if pre[p] == post[q-1] { // 左子树前序首 == 后序尾，整段归左
			root.Left = buildTree889(pre, post, p, ph, ol, q)
		} else {
			l := ol
			for post[l] != pre[p] {
				l++
			} // post.index(pre[0])
			r := p
			for pre[r] != post[q-1] {
				r++
			} // pre.index(post[-1])
			root.Left = buildTree889(pre, post, p, r, ol, l+1)
			root.Right = buildTree889(pre, post, r, ph, l+1, q)
		}
	}
	return root
}

func constructFromPrePost(pre []int, post []int) *TreeNode {
	return buildTree889(pre, post, 0, len(pre), 0, len(post))
}
