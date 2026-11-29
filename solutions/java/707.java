// 707. Design Linked List
import java.util.*;
class MyLinkedList {
    private class DNode {
        int val; DNode pre, next;
        DNode(int v) { val = v; }
    }
    private DNode head, tail;
    private int size;

    // 在 preNode 之后插入新节点
    private void add(DNode preNode, int val) {
        DNode node = new DNode(val);
        node.pre = preNode;
        node.next = preNode.next;
        preNode.next.pre = node;
        preNode.next = node;
        size++;
    }
    // 移除指定节点
    private void remove(DNode node) {
        node.pre.next = node.next;
        node.next.pre = node.pre;
    }
    // 从 cur 向后走 (end-start) 步
    private DNode forward(int start, int end, DNode cur) {
        while (start != end) { start++; cur = cur.next; }
        return cur;
    }
    // 从 cur 向前走 (start-end) 步
    private DNode backward(int start, int end, DNode cur) {
        while (start != end) { start--; cur = cur.pre; }
        return cur;
    }

    // 头尾哨兵节点
    public MyLinkedList() {
        head = new DNode(-1);
        tail = new DNode(-1);
        head.next = tail;
        tail.pre = head;
        size = 0;
    }

    public int get(int index) {
        if (index >= 0 && index <= size / 2)
            return forward(0, index, head.next).val;
        else if (size / 2 < index && index < size)
            return backward(size - 1, index, tail.pre).val;
        return -1;
    }

    public void addAtHead(int val) { add(head, val); }

    public void addAtTail(int val) { add(tail.pre, val); }

    public void addAtIndex(int index, int val) {
        if (index >= 0 && index <= size / 2)
            add(forward(0, index, head.next).pre, val);
        else if (size / 2 < index && index <= size)
            add(backward(size, index, tail).pre, val);
    }

    public void deleteAtIndex(int index) {
        if (index >= 0 && index <= size / 2) {
            remove(forward(0, index, head.next)); size--;
        } else if (size / 2 < index && index < size) {
            remove(backward(size - 1, index, tail.pre)); size--;
        }
    }
}
