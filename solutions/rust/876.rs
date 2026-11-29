// 876. Middle of the Linked List
impl Solution {
    // 先统计节点数量，再移动 cur 到中间位置，take 出中间节点开始的子链
    pub fn middle_node(mut head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 统计节点数量
        let mut n = 0;
        {
            let mut c = &head;
            while let Some(node) = c {
                n += 1;
                c = &node.next;
            }
        }
        // 前进到中间位置
        let mut cur = &mut head;
        for _ in 0..(n / 2) {
            cur = &mut cur.as_mut().unwrap().next;
        }
        cur.take()
    }
}
