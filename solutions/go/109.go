// 109. Convert Sorted List to Binary Search Tree
package sol

type ListNode struct {
    Val  int
    Next *ListNode
}

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// build 递归从数组下标区间构造平衡 BST，取中点为根
func build(arr []int, l, r int) *TreeNode {
    if l > r {
        return nil
    }
    mid := (l + r) / 2
    node := &TreeNode{Val: arr[mid]}
    node.Left = build(arr, l, mid-1)
    node.Right = build(arr, mid+1, r)
    return node
}

// sortedListToBST 将有序链表转换为二叉搜索树
func sortedListToBST(head *ListNode) *TreeNode {
    arr := []int{}
    for p := head; p != nil; p = p.Next {
        arr = append(arr, p.Val)
    }
    return build(arr, 0, len(arr)-1)
}
