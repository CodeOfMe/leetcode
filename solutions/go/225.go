// 225. Implement Stack using Queues
package sol

// MyStack 用切片当栈存储，栈顶在末尾，忠实还原 Python 里 append / pop 的语义。
type MyStack struct {
	data []int
}

// Constructor 初始化栈数据结构。
func Constructor() *MyStack {
	return &MyStack{}
}

// Push 将元素 x 压入栈顶。
func (s *MyStack) Push(x int) {
	s.data = append(s.data, x)
}

// Pop 移除并返回栈顶元素。
func (s *MyStack) Pop() int {
	x := s.data[len(s.data)-1]
	s.data = s.data[:len(s.data)-1]
	return x
}

// Top 返回栈顶元素，不移除。
func (s *MyStack) Top() int {
	return s.data[len(s.data)-1]
}

// Empty 判断栈是否为空。
func (s *MyStack) Empty() bool {
	return len(s.data) == 0
}
