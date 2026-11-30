// 622. Design Circular Queue
package sol

// MyCircularQueue 循环队列：定长数组 + 头指针 + 计数实现。
type MyCircularQueue struct {
    data []int
    cap  int // 容量 k
    size int // 当前元素个数
    head int // 队头下标
}

// Constructor 初始化循环队列，大小为 k。
func Constructor(k int) MyCircularQueue {
    n := k
    if n < 1 {
        n = 1
    }
    return MyCircularQueue{data: make([]int, n), cap: k, size: 0, head: 0}
}

// EnQueue 向队尾插入元素，队列满则失败。
func (q *MyCircularQueue) EnQueue(value int) bool {
    if q.size < q.cap {
        tail := (q.head + q.size) % q.cap
        q.data[tail] = value
        q.size++
        return true
    }
    return false
}

// DeQueue 从队头删除元素，队列空则失败。
func (q *MyCircularQueue) DeQueue() bool {
    if q.size > 0 {
        q.head = (q.head + 1) % q.cap
        q.size--
        return true
    }
    return false
}

// Front 队头元素，空则 -1。
func (q *MyCircularQueue) Front() int {
    if q.IsEmpty() {
        return -1
    }
    return q.data[q.head]
}

// Rear 队尾元素，空则 -1。
func (q *MyCircularQueue) Rear() int {
    if q.IsEmpty() {
        return -1
    }
    return q.data[(q.head+q.size-1)%q.cap]
}

// IsEmpty 队列是否为空。
func (q *MyCircularQueue) IsEmpty() bool {
    return q.size == 0
}

// IsFull 队列是否已满。
func (q *MyCircularQueue) IsFull() bool {
    return q.size == q.cap
}
