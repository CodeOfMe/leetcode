// 432. All O`one Data Structure
import java.util.*;

// 节点类：包含键、计数值，以及前后指针
class AONode {
    String key;
    int value;
    AONode next, pre;
    AONode(String key, int value) {
        this.key = key;
        this.value = value;
    }
}

class AllOne {
    Map<Integer, AONode> first = new HashMap<>(); // 小于等于当前值的第一个节点
    Map<Integer, AONode> last = new HashMap<>();  // 大于等于当前值的最后一个节点
    Map<String, AONode> keys = new HashMap<>();   // 键到节点的映射
    AONode head, tail;                             // 头尾哨兵

    // 将节点插到 prev 之后
    private void add(AONode prev, AONode node) {
        node.pre = prev;
        node.next = prev.next;
        node.pre.next = node;
        node.next.pre = node;
    }

    // 从双向链表移除节点
    private void remove(AONode node) {
        node.pre.next = node.next;
        node.next.pre = node.pre;
    }

    // 移除节点前维护 first/last 映射
    private void process(AONode node) {
        int v = node.value;
        if (last.get(v) == node && node.pre.value != v) {
            first.remove(v);
            last.remove(v);
        } else if (first.get(v) == node) {
            first.put(v, node.next);
        } else if (last.get(v) == node) {
            last.put(v, node.pre);
        }
    }

    // 重新插入并更新映射，d 为 +1 或 -1
    private void process2(AONode node, AONode prev, String key, int d) {
        if (keys.containsKey(key)) {
            if (last.containsKey(node.value + d)) {
                add(last.get(node.value + d), node);
            } else if (last.containsKey(node.value)) {
                add(last.get(node.value), node);
            } else {
                add(prev, node);
            }
        } else if (last.containsKey(1)) {
            node = new AONode(key, 0);
            add(last.get(1), node);
        } else {
            node = new AONode(key, 0);
            add(head, node);
        }
        node.value += d;
        last.put(node.value, node);
        if (!first.containsKey(node.value)) first.put(node.value, node);
        if (!keys.containsKey(key)) keys.put(key, node);
    }

    public AllOne() {
        head = new AONode("", -1);
        tail = new AONode("", -1);
        head.next = tail;
        tail.pre = head;
    }

    public void inc(String key) {
        if (keys.containsKey(key)) {
            AONode node = keys.get(key);
            AONode prev = node.pre;
            process(node);
            remove(node);
            process2(node, prev, key, 1);
        } else {
            process2(null, null, key, 1);
        }
    }

    public void dec(String key) {
        if (keys.containsKey(key)) {
            AONode node = keys.get(key);
            AONode prev = node.pre;
            process(node);
            remove(node);
            if (node.value != 1) {
                process2(node, prev, key, -1);
            } else {
                keys.remove(key);
            }
        }
    }

    public String getMaxKey() {
        return tail.pre != head ? tail.pre.key : "";
    }

    public String getMinKey() {
        return head.next != tail ? head.next.key : "";
    }
}
