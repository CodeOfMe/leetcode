// 558. Intersection of Two Quad Trees
import java.util.*;
class Solution {
    // 递归求两棵四叉树的按位或交集：
    // 若 q1 是叶子，返回 q1（其 val 为真）否则 q2；q2 叶子同理；
    // 否则递归四个象限，若结果都是叶子且值相同则合并成一个叶子
    public Node intersect(Node quadTree1, Node quadTree2) {
        if (quadTree1.isLeaf) {
            return quadTree1.val ? quadTree1 : quadTree2;
        } else if (quadTree2.isLeaf) {
            return quadTree2.val ? quadTree2 : quadTree1;
        }
        Node tLeft = intersect(quadTree1.topLeft, quadTree2.topLeft);
        Node tRight = intersect(quadTree1.topRight, quadTree2.topRight);
        Node bLeft = intersect(quadTree1.bottomLeft, quadTree2.bottomLeft);
        Node bRight = intersect(quadTree1.bottomRight, quadTree2.bottomRight);

        if (tLeft.isLeaf && tRight.isLeaf && bLeft.isLeaf && bRight.isLeaf &&
                tLeft.val == tRight.val && tLeft.val == bLeft.val && tLeft.val == bRight.val) {
            // 合并为一个叶子节点
            return new Node(tLeft.val, true, null, null, null, null);
        }
        // 非叶子节点
        return new Node(false, false, tLeft, tRight, bLeft, bRight);
    }
}

// 四叉树节点
class Node {
    public boolean val;
    public boolean isLeaf;
    public Node topLeft;
    public Node topRight;
    public Node bottomLeft;
    public Node bottomRight;

    public Node() { this.val = false; this.isLeaf = false; this.topLeft = null; this.topRight = null; this.bottomLeft = null; this.bottomRight = null; }
    public Node(boolean _val, boolean _isLeaf) { this.val = _val; this.isLeaf = _isLeaf; this.topLeft = null; this.topRight = null; this.bottomLeft = null; this.bottomRight = null; }
    public Node(boolean _val, boolean _isLeaf, Node _topLeft, Node _topRight, Node _bottomLeft, Node _bottomRight) {
        this.val = _val; this.isLeaf = _isLeaf; this.topLeft = _topLeft; this.topRight = _topRight; this.bottomLeft = _bottomLeft; this.bottomRight = _bottomRight;
    }
}
