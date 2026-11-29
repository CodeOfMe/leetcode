// 817. Components in Linked List
impl Solution {
    // 统计链表里“连续在 G 中的节点段”的个数：遇到一段 G 节点算一个连通分量
    pub fn num_components(head: Option<Box<ListNode>>, g: Vec<i32>) -> i32 {
        let set_g: std::collections::HashSet<i32> = g.into_iter().collect();
        let mut num_connected = 0;
        let mut cur = head;
        loop {
            let mut node = match cur {
                Some(n) => n,
                None => break,
            };
            if !set_g.contains(&node.val) {
                cur = node.next.take();
                continue;
            }
            // 连续 G 段：一直走到不在 G 的节点或链表尾
            loop {
                if set_g.contains(&node.val) {
                    match node.next.take() {
                        Some(next) => node = next,
                        None => {
                            cur = None;
                            break;
                        }
                    }
                } else {
                    cur = Some(node);
                    break;
                }
            }
            num_connected += 1;
        }
        num_connected
    }
}
