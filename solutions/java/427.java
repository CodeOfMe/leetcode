// 427. Construct Quad Tree
import java.util.*;

// 四叉树节点
class Node {
    public boolean val;
    public boolean isLeaf;
    public Node topLeft;
    public Node topRight;
    public Node bottomLeft;
    public Node bottomRight;

    public Node() {
        this.val = false;
        this.isLeaf = false;
        this.topLeft = null;
        this.topRight = null;
        this.bottomLeft = null;
        this.bottomRight = null;
    }

    public Node(boolean _val, boolean _isLeaf) {
        this.val = _val;
        this.isLeaf = _isLeaf;
        this.topLeft = null;
        this.topRight = null;
        this.bottomLeft = null;
        this.bottomRight = null;
    }

    public Node(boolean _val, boolean _isLeaf, Node _topLeft, Node _topRight, Node _bottomLeft, Node _bottomRight) {
        this.val = _val;
        this.isLeaf = _isLeaf;
        this.topLeft = _topLeft;
        this.topRight = _topRight;
        this.bottomLeft = _bottomLeft;
        this.bottomRight = _bottomRight;
    }
}

class Solution {
    // 深度优先递归构建四叉树：边长为 1 时返回叶子；否则递归四个象限，
    // 若四个子节点都是叶子且值相同则合并成一个叶子，否则返回非叶子节点
    public Node construct(int[][] grid) {
        if (grid.length > 0)
            return dfs(grid, 0, 0, grid.length);
        return null;
    }

    private Node dfs(int[][] grid, int x, int y, int l) {
        if (l == 1) {
            // 当前子区域只有一个元素，返回叶子结点
            return new Node(grid[x][y] == 1, true, null, null, null, null);
        }
        Node tLeft = dfs(grid, x, y, l / 2);              // 左上
        Node tRight = dfs(grid, x, y + l / 2, l / 2);     // 右上
        Node bLeft = dfs(grid, x + l / 2, y, l / 2);      // 左下
        Node bRight = dfs(grid, x + l / 2, y + l / 2, l / 2); // 右下

        boolean value = tLeft.val || tRight.val || bLeft.val || bRight.val; // 当前子树的值

        if (tLeft.isLeaf && tRight.isLeaf && bLeft.isLeaf && bRight.isLeaf &&
            tLeft.val == tRight.val && tLeft.val == bLeft.val && tLeft.val == bRight.val) {
            // 所有子节点都是叶子且值相同，合并为一个叶子结点
            return new Node(value, true, null, null, null, null);
        } else {
            // 否则返回非叶子结点
            return new Node(value, false, tLeft, tRight, bLeft, bRight);
        }
    }
}
