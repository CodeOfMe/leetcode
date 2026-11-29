// 1188. Design Bounded Blocking Queue
use std::collections::VecDeque;
use std::sync::{Condvar, Mutex};

// 用 Mutex + 两个 Condvar 实现阻塞队列，对应 Python 里的两个信号量
pub struct BoundedBlockingQueue {
    capacity: usize,
    queue: Mutex<VecDeque<i32>>,
    not_full: Condvar,   // 有空位
    not_empty: Condvar,  // 有元素
}

impl BoundedBlockingQueue {
    fn new(capacity: i32) -> Self {
        BoundedBlockingQueue {
            capacity: capacity as usize,
            queue: Mutex::new(VecDeque::new()),
            not_full: Condvar::new(),
            not_empty: Condvar::new(),
        }
    }

    // 入队：阻塞直到有空余空间
    fn enqueue(&self, element: i32) {
        let mut q = self.queue.lock().unwrap();
        while q.len() == self.capacity {
            q = self.not_full.wait(q).unwrap();
        }
        q.push_back(element);
        self.not_empty.notify_one();
    }

    // 出队：阻塞直到有元素可取
    fn dequeue(&self) -> i32 {
        let mut q = self.queue.lock().unwrap();
        while q.is_empty() {
            q = self.not_empty.wait(q).unwrap();
        }
        let val = q.pop_front().unwrap();
        self.not_full.notify_one();
        val
    }

    fn size(&self) -> i32 {
        let q = self.queue.lock().unwrap();
        q.len() as i32
    }
}
