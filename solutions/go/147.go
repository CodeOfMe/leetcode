// 147. Insertion Sort List
package sol

import "math"

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

// 使用插入排序对链表进行排序
func insertionSortList(head *ListNode) *ListNode {
	ref := &ListNode{Val: math.MinInt64, Next: head}
	n := 0
	for head != nil {
		// 创建新的节点并初始化
		inserted := &ListNode{Val: head.Val}
		curr, prev := ref.Next, ref
		n++
		// 遍历已排序部分，找到插入位置
		for i := 0; i < n-1; i++ {
			if inserted.Val < curr.Val {
				prev.Next, inserted.Next = inserted, curr
				// 如果是最后一个节点，则断开链表
				if i >= n-2 {
					curr.Next = nil
				}
				break
			} else {
				prev, curr = curr, curr.Next
			}
		}
		// 移动未排序部分的头指针
		head = head.Next
	}
	return ref.Next
}
