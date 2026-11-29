// 173. Binary Search Tree Iterator
import java.util.*;
class TreeNode { int val; TreeNode left, right; TreeNode(int v){val=v;} }

class BSTIterator {
    // 用栈维护中序遍历：栈里始终保存一路向左的路径
    private Deque<TreeNode> st = new ArrayDeque<>();

    // 将当前节点及其所有左子节点压栈
    private void pushAll(TreeNode node) {
        while (node != null) { st.push(node); node = node.left; }
    }

    public BSTIterator(TreeNode root) { pushAll(root); }

    // 弹出栈顶即为下一个最小值，再把它的右子树压栈
    public int next() {
        TreeNode cur = st.pop();
        pushAll(cur.right);
        return cur.val;
    }

    public boolean hasNext() { return !st.isEmpty(); }
}
