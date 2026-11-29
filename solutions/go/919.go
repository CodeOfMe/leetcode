// 919. Complete Binary Tree Inserter
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// CBTInserter: arr 为层序数组，下标 i 的孩子在 2i+1 / 2i+2
type CBTInserter struct {
	arr []*TreeNode
}

func CBTInserterConstructor(root *TreeNode) CBTInserter {
	c := CBTInserter{}
	// 广度优先收集已有节点，构建自底向上的完全二叉树表示
	q := []*TreeNode{root}
	for head := 0; head < len(q); head++ {
		node := q[head]
		c.arr = append(c.arr, node)
		if node.Left != nil {
			q = append(q, node.Left)
		}
		if node.Right != nil {
			q = append(q, node.Right)
		}
	}
	return c
}

// Insert 插入节点，返回插入节点的父节点值
func (this *CBTInserter) Insert(v int) int {
	parent := this.arr[(len(this.arr)-1)/2]
	child := &TreeNode{Val: v}
	if len(this.arr)%2 == 0 {
		parent.Right = child // len 为偶数填右孩子
	} else {
		parent.Left = child // 否则填左孩子
	}
	this.arr = append(this.arr, child)
	return parent.Val
}

func (this *CBTInserter) Get_root() *TreeNode {
	return this.arr[0]
}
