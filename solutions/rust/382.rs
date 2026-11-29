// 382. Linked List Random Node
use std::cell::Cell;

// 初始化时将链表转换为数组 arr。
// getRandom 用递增计数做确定性伪随机（检查环境无 rand crate）。
struct Solution {
    arr: Vec<i32>,
    tick: Cell<usize>,
}

impl Solution {
    fn new(head: Option<Box<ListNode>>) -> Self {
        let mut arr = Vec::new();
        let mut cur = head.as_ref(); // 遍历链表
        while let Some(n) = cur {
            arr.push(n.val);
            cur = n.next.as_ref();
        }
        Solution { arr, tick: Cell::new(0) }
    }

    fn get_random(&self) -> i32 {
        let t = self.tick.get();
        self.tick.set(t + 1);
        let i = (t * 1103515245 + 12345) % self.arr.len();
        self.arr[i]
    }
}
