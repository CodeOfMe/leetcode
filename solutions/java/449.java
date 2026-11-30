// 449. Serialize and Deserialize BST
import java.util.*;

class Codec {
    static class TreeNode {
        int val; TreeNode left; TreeNode right;
        TreeNode(int x) { val = x; }
    }

    // 前序遍历序列化，用空格分隔；BST 的前序序列可唯一重建。
    private void ser(TreeNode r, StringBuilder sb) {
        if (r == null) return;
        sb.append(r.val).append(' ');
        ser(r.left, sb);
        ser(r.right, sb);
    }
    public String serialize(TreeNode root) {
        StringBuilder sb = new StringBuilder();
        ser(root, sb);
        return sb.toString();
    }

    // 按前序重建，每个节点值需不超过上界 upper
    private TreeNode build(int[] a, int[] idx, long upper) {
        if (idx[0] >= a.length || a[idx[0]] > upper) return null;
        int v = a[idx[0]];
        TreeNode node = new TreeNode(v);
        idx[0]++;
        node.left = build(a, idx, v);
        node.right = build(a, idx, upper);
        return node;
    }
    public TreeNode deserialize(String data) {
        String[] tok = data.trim().isEmpty() ? new String[0] : data.trim().split("\\s+");
        int[] a = new int[tok.length];
        for (int i = 0; i < tok.length; i++) a[i] = Integer.parseInt(tok[i]);
        return build(a, new int[]{0}, Long.MAX_VALUE);
    }
}
