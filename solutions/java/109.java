// 109. Convert Sorted List to Binary Search Tree
class Solution {
    // 递归从数组下标区间构造平衡 BST，取中点为根
    private TreeNode build(int[] arr, int l, int r) {
        if (l > r) return null;
        int mid = (l + r) / 2;
        TreeNode node = new TreeNode(arr[mid]);
        node.left = build(arr, l, mid - 1);
        node.right = build(arr, mid + 1, r);
        return node;
    }

    // 将有序链表转换为二叉搜索树
    public TreeNode sortedListToBST(ListNode head) {
        java.util.List<Integer> list = new java.util.ArrayList<>();
        for (ListNode p = head; p != null; p = p.next) list.add(p.val);
        int[] arr = new int[list.size()];
        for (int i = 0; i < arr.length; i++) arr[i] = list.get(i);
        return build(arr, 0, arr.length - 1);
    }
}

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}

class TreeNode {
    int val;
    TreeNode left;
    TreeNode right;
    TreeNode(int x) { val = x; }
}
