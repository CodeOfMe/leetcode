// 641. Design Circular Deque
package sol

// MyCircularDeque 用循环数组实现双端队列：head 指向队首，count 记录当前元素个数
type MyCircularDeque struct {
	arr   []int
	k     int
	head  int
	count int
}

// Constructor 初始化容量为 k 的循环双端队列
func Constructor(k int) MyCircularDeque {
	return MyCircularDeque{arr: make([]int, k), k: k, head: 0, count: 0}
}

// InsertFront 在队首插入元素
func (d *MyCircularDeque) InsertFront(value int) bool {
	if d.count == d.k {
		return false
	}
	d.head = (d.head - 1 + d.k) % d.k
	d.arr[d.head] = value
	d.count++
	return true
}

// InsertLast 在队尾插入元素
func (d *MyCircularDeque) InsertLast(value int) bool {
	if d.count == d.k {
		return false
	}
	d.arr[(d.head+d.count)%d.k] = value
	d.count++
	return true
}

// DeleteFront 删除队首元素
func (d *MyCircularDeque) DeleteFront() bool {
	if d.count == 0 {
		return false
	}
	d.head = (d.head + 1) % d.k
	d.count--
	return true
}

// DeleteLast 删除队尾元素
func (d *MyCircularDeque) DeleteLast() bool {
	if d.count == 0 {
		return false
	}
	d.count--
	return true
}

// GetFront 获取队首元素，空则返回 -1
func (d *MyCircularDeque) GetFront() int {
	if d.count == 0 {
		return -1
	}
	return d.arr[d.head]
}

// GetRear 获取队尾元素，空则返回 -1
func (d *MyCircularDeque) GetRear() int {
	if d.count == 0 {
		return -1
	}
	return d.arr[(d.head+d.count-1)%d.k]
}

// IsEmpty 判断队列是否为空
func (d *MyCircularDeque) IsEmpty() bool { return d.count == 0 }

// IsFull 判断队列是否已满
func (d *MyCircularDeque) IsFull() bool { return d.count == d.k }
