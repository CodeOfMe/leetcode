// 25. Reverse Nodes in k-Group
impl Solution {
    pub fn reverse_k_group(head: Option<Box<ListNode>>, k: i32) -> Option<Box<ListNode>> {
        // 反转每 k 个节点的链表组，不足 k 个的尾部保持原序
        let k = k as usize;

        // 把所有节点取出到 Vec，便于按组处理
        let mut nodes: Vec<Box<ListNode>> = Vec::new();
        let mut cur = head;
        while let Some(mut node) = cur {
            cur = node.next.take();
            nodes.push(node);
        }

        // 检查每段是否达到 k 个节点：满 k 个则反转，不足 k 个保持原序
        let n = nodes.len();
        let mut i = 0;
        while i + k <= n {
            nodes[i..i + k].reverse(); // 反转 k 个节点
            i += k;
        }

        // 倒序头插，按处理后的顺序重新串接成新链表
        let mut result: Option<Box<ListNode>> = None;
        for mut node in nodes.into_iter().rev() {
            node.next = result;
            result = Some(node);
        }
        result // 返回新的头结点
    }
}
