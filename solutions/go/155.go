// 155. Min Stack
package sol

// MinStack 最小栈，栈中每个元素同时记录当前最小值。
type MinStack struct {
	data [][2]int
}

// Constructor 初始化最小栈结构。
func Constructor() *MinStack {
	return &MinStack{}
}

// Push 将元素 x 压入栈中。同时记录压入后的最小值。
func (s *MinStack) Push(x int) {
	if len(s.data) == 0 || x < s.data[len(s.data)-1][1] {
		s.data = append(s.data, [2]int{x, x})
	} else {
		s.data = append(s.data, [2]int{x, s.data[len(s.data)-1][1]})
	}
}

// Pop 弹出栈顶元素。
func (s *MinStack) Pop() {
	s.data = s.data[:len(s.data)-1]
}

// Top 获取栈顶的值，但不弹出。
func (s *MinStack) Top() int {
	return s.data[len(s.data)-1][0]
}

// GetMin 返回栈中的最小值。
func (s *MinStack) GetMin() int {
	return s.data[len(s.data)-1][1]
}
