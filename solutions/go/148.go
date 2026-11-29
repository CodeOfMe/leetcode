// 148. Sort List
package sol

import "sort"

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

func sortList(head *ListNode) *ListNode {
	// 将链表中的数值提取到列表中并排序
	ls := []int{}
	for head != nil {
		ls = append(ls, head.Val)
		head = head.Next
	}

	// 如果列表为空，则返回空链表，否则进行后续操作
	if len(ls) == 0 {
		return nil
	}
	sort.Ints(ls)

	root := &ListNode{Val: ls[0]}
	head = root
	// 遍历排序后的列表，并构建新的有序链表
	for i := 1; i < len(ls); i++ {
		head.Next = &ListNode{Val: ls[i]}
		head = head.Next
	}
	return root
}
