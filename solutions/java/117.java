// 117. Populating Next Right Pointers in Each Node II
class Solution {
    // 用虚拟头结点串起下一层，逐层用 next 横向推进，O(1) 额外空间
    public Node connect(Node root) {
        Node dummy = new Node(-1);           // 虚拟头结点，简化拼接
        Node tmp = dummy;
        Node res = root;
        while (root != null) {
            while (root != null) {           // 遍历当前层所有节点
                if (root.left != null) { tmp.next = root.left; tmp = tmp.next; }
                if (root.right != null) { tmp.next = root.right; tmp = tmp.next; }
                root = root.next;
            }
            root = dummy.next;               // 进入下一层首节点
            tmp = dummy;
            dummy.next = null;               // 清空，准备下一轮
        }
        return res;
    }
}

class Node {
    public int val;
    public Node left;
    public Node right;
    public Node next;
    public Node() {}
    public Node(int _val) { val = _val; }
}
