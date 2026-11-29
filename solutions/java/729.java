// 729. My Calendar I
import java.util.*;

class Node {
    int s, e;        // 起始时间 / 结束时间
    Node left;       // 左子节点
    Node right;      // 右子节点

    Node(int s, int e) {
        this.s = s;
        this.e = e;
        this.left = null;
        this.right = null;
    }
}

class MyCalendar {
    Node root; // 根节点，初始为空

    public MyCalendar() {
        this.root = null;
    }

    // 辅助函数用于递归地在二叉树中预定时间。返回是否成功预定。
    private boolean bookHelper(int s, int e, Node node) {
        if (s >= node.e) {
            // 如果新预定的开始时间在当前节点结束时间之后
            if (node.right != null) {
                // 有右子节点则递归检查右子树
                return bookHelper(s, e, node.right);
            } else {
                // 没有右子节点，创建一个并返回成功标志
                node.right = new Node(s, e);
                return true;
            }
        } else if (e <= node.s) {
            // 如果新预定的结束时间在当前节点开始时间之前
            if (node.left != null) {
                // 有左子节点则递归检查左子树
                return bookHelper(s, e, node.left);
            } else {
                // 没有左子节点，创建一个并返回成功标志
                node.left = new Node(s, e);
                return true;
            }
        } else {
            return false; // 时间冲突
        }
    }

    // 预定时间。返回是否成功预定。
    public boolean book(int start, int end) {
        if (root == null) {
            // 如果根节点为空，初始化树并返回成功标志
            root = new Node(start, end);
            return true;
        }
        return bookHelper(start, end, root);
    }
}
