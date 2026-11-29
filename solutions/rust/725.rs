// 725. Split Linked List in Parts
impl Solution {
    pub fn split_list_to_parts(
        mut root: Option<Box<ListNode>>,
        k: i32,
    ) -> Vec<Option<Box<ListNode>>> {
        // 计算链表总长度
        let mut n = 0;
        {
            let mut node = &root;
            while let Some(nd) = node {
                n += 1;
                node = &nd.next;
            }
        }
        let k = k as usize;
        let count = n / k; // 每部分的基本长度
        let mut residual = n % k; // 分配给前几部分的剩余节点数

        let mut ret: Vec<Option<Box<ListNode>>> = (0..k).map(|_| None).collect();
        let mut i = 0;
        let mut prev = root.take();
        while prev.is_some() && i < k {
            // 当前部分的起始节点
            let head = prev.take().unwrap();
            let mut leftover = count; // 基本长度计数器
            ret[i] = Some(head);
            i += 1;

            // 通过可变的节点引用遍历到当前部分的尾部
            let mut cur: &mut Option<Box<ListNode>> = &mut ret[i - 1];
            // 遍历到当前部分基本长度减一的节点
            while leftover > 1 {
                if let Some(nd) = cur {
                    cur = &mut nd.next;
                } else {
                    break;
                }
                leftover -= 1;
            }
            // 还有剩余节点且基本长度非零则再分配一个节点
            if count != 0 && residual > 0 {
                if let Some(nd) = cur {
                    cur = &mut nd.next;
                }
                residual -= 1;
            }
            // 取出下一个部分的起始节点并断开连接
            let mut next_start: Option<Box<ListNode>> = None;
            if let Some(nd) = cur {
                next_start = nd.next.take();
            }
            prev = next_start;
        }
        ret
    }
}
