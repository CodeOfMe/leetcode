// 1188. Design Bounded Blocking Queue
package sol

import "sync"

// 用互斥锁 + 两个条件变量实现阻塞队列，对应 Python 里的两个信号量
type BoundedBlockingQueue struct {
    capacity int
    q        []int
    mu       sync.Mutex
    notFull  sync.Cond  // 有空位
    notEmpty sync.Cond  // 有元素
}

func NewBoundedBlockingQueue(capacity int) *BoundedBlockingQueue {
    b := &BoundedBlockingQueue{capacity: capacity}
    b.notFull.L = &b.mu
    b.notEmpty.L = &b.mu
    return b
}

// 入队：阻塞直到有空余空间
func (b *BoundedBlockingQueue) Enqueue(element int) {
    b.mu.Lock()
    for len(b.q) == b.capacity {
        b.notFull.Wait()
    }
    b.q = append(b.q, element)
    b.notEmpty.Signal()
    b.mu.Unlock()
}

// 出队：阻塞直到有元素可取
func (b *BoundedBlockingQueue) Dequeue() int {
    b.mu.Lock()
    for len(b.q) == 0 {
        b.notEmpty.Wait()
    }
    val := b.q[0]
    b.q = b.q[1:]
    b.notFull.Signal()
    b.mu.Unlock()
    return val
}

func (b *BoundedBlockingQueue) Size() int {
    b.mu.Lock()
    defer b.mu.Unlock()
    return len(b.q)
}
