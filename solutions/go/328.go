// 328. 奇偶链表
package sol

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

// oddEvenList 将奇数位置节点和偶数位置节点分离，奇数段在前偶数段在后
func oddEvenList(head *ListNode) *ListNode {
	root := head
	i := 1
	var last *ListNode  // 记录最后一个奇数位置节点
	var first *ListNode // 第一个偶数节点
	if head != nil && head.Next != nil {
		first = head.Next
	}

	for head != nil {
		latter := head.Next           // 当前节点的后继节点
		if i%2 != 0 {
			last = head // 奇数位置节点连接到 last 上
		}
		if head.Next != nil {
			head.Next = head.Next.Next // 跳过一个偶数节点
		}
		head = latter
		i++
	}
	if last != nil {
		last.Next = first // 将奇数段与偶数段相连
	}
	return root // 返回重组后的链表头
}
