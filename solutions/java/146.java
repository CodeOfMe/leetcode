// 146. LRU Cache
import java.util.*;

class Node {  // 节点类
    int key, val;
    Node next, pre;  // 后继节点 / 前驱节点
    Node(int key, int val) {
        this.key = key;
        this.val = val;
    }
}

class LRUCache {
    Map<Integer, Node> dic = new HashMap<>();  // 存储键值对的字典
    int n;  // 缓存容量
    Node head, tail;  // 头尾节点，用于双端链表实现缓存

    // 移除链表中的指定节点，并更新字典
    private void remove(Node node) {
        node.pre.next = node.next;
        node.next.pre = node.pre;
        dic.remove(node.key);
    }

    // 将新节点添加到链表尾部，并更新字典
    private void add(Node node) {
        node.pre = tail.pre;
        node.next = tail;
        tail.pre.next = node;
        tail.pre = node;
        dic.put(node.key, node);
    }

    public LRUCache(int capacity) {
        n = capacity;
        head = tail = new Node(0, 0);
        head.next = tail;
        tail.pre = head;
    }

    // 获取键对应的值，并将该元素移动到链表末尾
    public int get(int key) {
        if (dic.containsKey(key)) {
            Node node = dic.get(key);
            remove(node);
            add(node);
            return node.val;
        }
        return -1;
    }

    // 插入新元素到缓存中，如果已存在，则更新值并移动至末尾
    public void put(int key, int value) {
        if (dic.containsKey(key)) {
            remove(dic.get(key));
        }
        Node node = new Node(key, value);
        add(node);
        if (dic.size() > n) {
            remove(head.next);
        }
    }
}
