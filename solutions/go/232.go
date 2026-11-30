// 232. Implement Queue using Stacks
package sol

// MyQueue 用切片当存储，队首在前，忠实还原 Python 里 append / pop(0) 的语义。
type MyQueue struct {
	data []int
	head int
}

// Constructor 初始化队列数据结构。
func Constructor() *MyQueue {
	return &MyQueue{}
}

// Push 将元素 x 添加到队列末尾。
func (q *MyQueue) Push(x int) {
	q.data = append(q.data, x)
}

// Pop 移除并返回队列前端的元素。
func (q *MyQueue) Pop() int {
	front := q.data[q.head]
	q.head++
	return front
}

// Peek 返回队列前端的元素，不移除它。
func (q *MyQueue) Peek() int {
	return q.data[q.head]
}

// Empty 检查队列是否为空。
func (q *MyQueue) Empty() bool {
	return q.head == len(q.data)
}
