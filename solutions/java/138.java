// 138. Copy List with Random Pointer
import java.util.*;

class Solution {
    // 复制随机链表：用字典存储新旧节点映射，便于快速查找
    public Node copyRandomList(Node head) {
        // 使用字典存储新旧节点的映射关系，懒创建新节点
        Map<Node, Node> dic = new HashMap<>();
        dic.put(null, null); // 处理空指针情况

        // 遍历原链表构建新的链表结构
        Node n = head;
        while (n != null) {
            // 懒创建：若 n 对应的新节点不存在则新建一个空节点
            if (!dic.containsKey(n)) dic.put(n, new Node(0));
            // 设置新节点的值、next 和 random 属性
            dic.get(n).val = n.val;
            if (!dic.containsKey(n.next)) dic.put(n.next, n.next == null ? null : new Node(0));
            dic.get(n).next = dic.get(n.next);
            if (!dic.containsKey(n.random)) dic.put(n.random, n.random == null ? null : new Node(0));
            dic.get(n).random = dic.get(n.random);
            n = n.next;
        }
        return dic.get(head); // 返回复制后的链表头节点
    }
}

// 本题节点带 random 指针，自行给出最小定义
class Node {
    int val;
    Node next;
    Node random;
    Node(int x) { val = x; }
}
