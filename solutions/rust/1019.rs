// 1019. Next Greater Node In Linked List
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    // 用最小堆（按节点值）找每个节点的下一个更大值，对应 Python heapq 解法。
    // BinaryHeap 默认大顶堆，用 Reverse 实现按 val 的小顶堆。
    pub fn next_larger_nodes(head: Option<Box<ListNode>>) -> Vec<i32> {
        let mut heap: BinaryHeap<Reverse<(i32, usize)>> = BinaryHeap::new();
        let mut res: Vec<i32> = Vec::new();
        let mut j = 0usize;
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            res.push(0);
            while let Some(&Reverse((v, i))) = heap.peek() {
                if v < node.val {
                    heap.pop();
                    res[i] = node.val;
                } else {
                    break;
                }
            }
            heap.push(Reverse((node.val, j)));
            j += 1;
            cur = node.next.as_ref();
        }
        res
    }
}
