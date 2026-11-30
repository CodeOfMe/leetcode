// 297. Serialize and Deserialize Binary Tree
import java.util.*;

class Codec {
    static class TreeNode {
        int val; TreeNode left; TreeNode right;
        TreeNode(int x) { val = x; }
    }

    // 层序 BFS：遇空节点写 "null#"，否则写 "val#"，与 Python 串格式一致。
    public String serialize(TreeNode root) {
        if (root == null) return "";
        StringBuilder sb = new StringBuilder();
        Deque<TreeNode> q = new ArrayDeque<>();
        q.add(root);
        while (!q.isEmpty()) {
            TreeNode node = q.poll();
            if (node == null) {
                sb.append("null#");
            } else {
                sb.append(node.val).append('#');
                q.add(node.left);
                q.add(node.right);
            }
        }
        return sb.toString();
    }

    // 按 '#' 切分后按层序重建。
    public TreeNode deserialize(String data) {
        if (data.isEmpty()) return null;
        String[] tok = data.split("#", -1);
        int p = 0;
        TreeNode root = new TreeNode(Integer.parseInt(tok[p++]));
        Deque<TreeNode> q = new ArrayDeque<>();
        q.add(root);
        while (!q.isEmpty()) {
            TreeNode node = q.poll();
            String l = tok[p++];
            String r = tok[p++];
            if (!l.equals("null")) {
                node.left = new TreeNode(Integer.parseInt(l));
                q.add(node.left);
            }
            if (!r.equals("null")) {
                node.right = new TreeNode(Integer.parseInt(r));
                q.add(node.right);
            }
        }
        return root;
    }
}
